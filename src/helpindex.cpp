#include "helpindex.h"
#include "language.h"
#include <QFile>
#include <QHash>
#include <QRegularExpression>
#include <QSet>
#include <QStringList>
#include <algorithm>
#include <cmath>

namespace nova {
namespace {
// People leave out accents when they search, so they don't count.
QString plain(const QString &text) {
    static const QRegularExpression marks("\\p{Mn}+");
    return text.toLower().normalized(QString::NormalizationForm_KD).remove(marks);
}
// Spanish words change their endings a lot: conectar, conecto, conectado. The
// start of a longer word stands for all of them, and counts less than the word.
constexpr int stem=6;
QStringList palabras(const QString &text) {
    static const QRegularExpression split("[^a-z0-9]+");
    static const QSet<QString> stop{"los","las","una","uno","unos","unas","del","que","con","por","para","como","cual","este","esta","esto","ese",
                                    "esa","eso","esos","esas","sus","mis","hay","pero","cuando","donde","desde","hasta","sin","ser","son","mas",
                                    "muy","tambien","puedo","puede","puedes","hago","hacer","quiero","otro","otra","varios","varias","tiene","tengo","solo","the"};
    QStringList terms;
    for (auto word:plain(text).split(split,Qt::SkipEmptyParts)) {
        // What it is called elsewhere.
        static const QHash<QString,QString> same{{"prender","encender"},{"prendo","encender"},{"prende","encender"},{"computadora","equipo"},{"computador","equipo"},
            {"ordenador","equipo"},{"raton","mouse"},{"clave","contrasena"},{"password","contrasena"},{"fichero","archivo"},{"ficheros","archivo"},
            {"audio","sonido"},{"lento","velocidad"},{"lenta","velocidad"},{"impresoras","imprimir"},{"impresora","imprimir"},{"anydesk","contrasena"},{"monitor","pantalla"},{"monitores","pantalla"},{"wol","wake"}};
        word=same.value(word,word);
        if (word.size()<3 || stop.contains(word)) continue;
        if (word.size()>5 && word.endsWith("es") && QString("lnrdzj").contains(word[word.size()-3])) word.chop(2);
        else if (word.size()>4 && word.endsWith('s')) word.chop(1);
        terms.push_back(word);
        if (word.size()>=stem) terms.push_back(word.left(stem)+'*');
    }
    return terms;
}
QStringList words(const QString &text) {
    static const QRegularExpression split("[^a-z0-9]+");
    static const QSet<QString> stop{"and","are","can","for","how","from","the","that","this","what","with",
                                    "does","where","why","you","your","use","have","there"};
    QStringList terms;
    for (auto word:text.toLower().split(split,Qt::SkipEmptyParts)) {
        if (word.size()<3 || stop.contains(word)) continue;
        if (word.size()>4 && word.endsWith('s') && !word.endsWith("ss")) word.chop(1);
        terms.push_back(word);
    }
    return terms;
}
struct Passage {
    QString source, text;
    QHash<QString,int> counts;
    int length=0;
};
class Guides {
    const bool spanish;
    QStringList terms(const QString &text) const {return spanish?palabras(text):words(text);}
    QList<Passage> passages;
    QHash<QString,int> frequency;
    double mean=0;
    void add(const QString &name,const QString &path) {
        QFile file(path);
        if (!file.open(QIODevice::ReadOnly)) return;
        static const QRegularExpression link(R"(\[([^\]]+)\]\([^)]+\))");
        auto title=name;
        bool code=false;
        for (auto line:QString::fromUtf8(file.readAll()).split('\n')) {
            line=line.trimmed();
            if (line.startsWith("```")) {code=!code;continue;}
            if (code || line.isEmpty() || line.startsWith("# ") || line.startsWith("|---")) continue;
            if (line.startsWith("##")) {title=name+" · "+line.mid(line.indexOf(' ')+1);continue;}
            line.replace(link,"\\1").remove("**").remove('`');
            if (line.startsWith('|')) line=line.mid(1,line.size()-2).trimmed().replace(" | ","  —  ");
            if (line.startsWith("- ")) line.remove(0,2);
            auto tokens=terms(line);
            if (tokens.size()<4) continue;
            // A short guide: what a section is about counts for each of its passages.
            if (spanish) tokens+=terms(title)+terms(title);
            Passage p{title,line,{},int(tokens.size())};
            for (const auto &word:tokens) ++p.counts[word];
            for (const auto &word:p.counts.keys()) ++frequency[word];
            mean+=p.length;
            passages.push_back(std::move(p));
        }
    }
public:
    explicit Guides(const QString &language):spanish(language=="es") {
        if (spanish) add("Guía",":/guides/desktop.es.md");
        else {
            add("Desktop",":/guides/desktop.md");
            add("Teams",":/guides/teams.md");
        }
        if (!passages.isEmpty()) mean/=passages.size();
    }
    bool knows(const QString &word) const {
        const auto all=terms(word);
        return std::any_of(all.begin(),all.end(),[this](const QString &term){return frequency.contains(term);});
    }
    QString search(const QString &query) const {
        auto terms=this->terms(query.left(160));
        terms.removeDuplicates();
        // BM25 gives uncommon terms more weight and normalizes for differing
        // paragraph lengths. Return the original passages in relevance order.
        QList<std::pair<double,int>> ranked;
        for (int i=0;i<passages.size();++i) {
            const auto &p=passages[i];
            double score=0;
            for (const auto &term:terms) {
                int hits=p.counts.value(term);
                if (!hits) continue;
                const double weight=std::log((passages.size()+1.)/(frequency.value(term)+.5));
                score+=(term.endsWith('*')?.4:1)*weight*hits*2.2/(hits+1.2*(.25+.75*p.length/mean));
            }
            if (score>0) ranked.append({-score,i});
        }
        if (ranked.isEmpty()) return {};
        std::sort(ranked.begin(),ranked.end());
        QStringList results;
        for (const auto &match:ranked) {
            const auto &p=passages[match.second];
            results.append(p.source+"\n"+p.text);
            if (results.size()==5) break;
        }
        return results.join("\n\n");
    }
    QString section(const QString &title) const {
        QStringList found;
        for (const auto &p:passages) if (p.source==title) found<<p.text;
        return found.join("\n\n");
    }
};
const Guides &guides() {
    static const Guides index("en");
    return index;
}
}
QString searchGuides(const QString &query,const QString &language) {
    if (language=="es") {
        static const Guides index("es");
        const auto known=index.search(query);
        // A name such as DirectOnly is only in the English guides, whatever the other words find.
        const auto asked=words(query.left(160));
        const bool more=std::any_of(asked.begin(),asked.end(),[](const QString &word){return guides().knows(word) && !index.knows(word);});
        if (!known.isEmpty() && !more) return known;
        if (!known.isEmpty()) return known+"\n\n"+tr("From the guides in English:")+"\n\n"+guides().search(query);
    }
    const auto found=guides().search(query);
    if (found.isEmpty()) return language=="en"?QString("No matches in the desktop or Teams guide. Try a term such as clipboard or relay."):
                                               tr("Nothing in the guides matches. Try another word.");
    return language=="es"?tr("From the guides in English:")+"\n\n"+found:found;
}
QString guideSection(const QString &title) {return guides().section(title);}
}
