#pragma once
#include <QImage>
#include <QPainter>
#include <QPainterPath>
#include <QtMath>

namespace nova::ui {
// The colors of the logo, the same in every theme. On dark the N is white.
inline const QColor brandInk("#0b0f14"),brandBlue("#22d3ee"),brandDeep("#0a8fad");
// The mark: an N in a square of 96, divided by one even gap into its first
// stroke with the diagonal and its last stroke. docs/mark.svg and the web pages
// repeat this shape. Give `pixels` for a small icon to put every upright edge
// on a whole pixel.
inline void drawMark(QPainter &p,QColor letter,QColor rest,int pixels=0) {
    const auto whole=[&](double v){return pixels?qRound(v*pixels/96)*96./pixels:v;};
    const double gap=pixels?qMax(96./pixels,whole(7)):7;
    const double stem=whole(25),inner=whole(64);
    QPainterPath n,last;
    for (QPointF at:{QPointF(stem+1,0),QPointF(inner,52.6),QPointF(inner,96),QPointF(stem,42),QPointF(stem,96),QPointF(0,96)}) n.lineTo(at);
    n.closeSubpath();
    last.addRect(QRectF(QPointF(inner+gap,0),QPointF(96,96)));
    p.setRenderHint(QPainter::Antialiasing);
    p.fillPath(n,letter);p.fillPath(last,rest);
}
// The mark with the name beside it, 96 high. The name is set in Instrument
// Sans (SIL Open Font License) and kept as outlines, so every computer shows
// the same letters.
constexpr double logoWidth=490;
inline void drawLogo(QPainter &p,QColor ink,QColor rest) {
    static const char steps[]=
        "MVHLLVHVHLLVZMQQQQQQQQQQQQZMQQQQQQQQQQZMLHLHLHLZMQQHVQQQQHQQQQVQQZMQQQQLVLQQQQQQLQQZMVHQQQQQQHVHQQQQ"
        "QQZMVHVZMQQQQQQQQQQQHVHLQQQQQQQQHQQZMQQHQQQQQQLQQQQQQHQQQQQQLQQQQZMVHVZMLLHLLLZ";
    static const float numbers[]={
        0.02,0,-56,13.72,40.06,-7,36.82,-6.22,-56,47.37,0,33.66,7.33,-49,10.56,-49.78,0,
        75.13,0.78,68.74,0.78,63.9,-1.85,59.06,-4.48,56.37,-9.19,53.67,-13.89,53.67,-19.99,
        53.67,-26.1,56.37,-30.69,59.08,-35.28,63.91,-37.86,68.74,-40.44,75.13,-40.44,81.6,
        -40.44,86.43,-37.86,91.26,-35.28,93.93,-30.69,96.6,-26.1,96.6,-19.99,96.6,-13.89,93.9,
        -9.19,91.2,-4.48,86.37,-1.85,81.54,0.78,75.13,0.78,75.13,-7.62,78.12,-7.62,80.48,
        -9.14,82.85,-10.66,84.23,-13.44,85.62,-16.22,85.62,-20.07,85.62,-25.73,82.62,-28.89,
        79.63,-32.04,75.13,-32.04,70.65,-32.04,67.65,-28.86,64.65,-25.67,64.65,-20.07,64.65,
        -16.22,66.03,-13.44,67.42,-10.66,69.79,-9.14,72.16,-7.62,75.13,-7.62,114.01,0,98.22,
        -39.67,109.58,122.08,-2.96,116.36,128.79,-39.67,139.83,124.04,0,169.41,0,168.97,-1.63,
        168.79,-3.53,168.62,-5.43,168.62,-8.01,168.29,-26.8,168.29,-29.63,166.6,-31.15,164.91,
        -32.67,161.51,-32.67,158.24,-32.67,156.3,-31.49,154.37,-30.32,153.87,-28.09,143.77,
        144.47,-33.54,149.16,-36.99,153.84,-40.44,161.86,-40.44,170.19,-40.44,174.51,-36.7,
        178.84,-32.95,178.84,-25.82,-8.01,178.84,-6.11,179.1,-4.16,179.36,-2.21,179.94,0,
        155.61,0.78,149.65,0.78,146.13,-2.22,142.61,-5.21,142.61,-10.24,142.61,-15.7,146.65,
        -18.98,150.7,-22.26,158.04,-23.3,170.08,-25.08,-18.64,159.78,-17.05,156.42,-16.54,
        154.79,-15.21,153.15,-13.89,153.15,-11.53,153.15,-9.36,154.69,-8.24,156.22,-7.12,158.89,
        -7.12,162.86,-7.12,165.57,-9.19,168.29,-11.25,168.29,-14.12,169.36,-8.04,167.74,-3.7,
        164.22,-1.46,160.7,0.78,155.61,0.78,194.44,0,-8.59,208.76,215.02,-8.59,219.42,-11.11,
        223.82,-13.64,226.14,-18.09,228.46,-22.54,228.46,-28.31,228.46,-34,226.17,-38.3,223.88,
        -42.59,219.49,-45,215.1,-47.41,208.76,-47.41,194.62,-56,208.76,218.05,-56,224.96,-52.6,
        231.86,-49.2,235.67,-42.94,239.47,-36.68,239.47,-28.16,239.47,-19.63,235.63,-13.29,
        231.79,-6.95,224.92,-3.48,218.05,0,208.84,0,187.83,0,-56,198.68,0,265.26,0.78,258.84,
        0.78,254.05,-1.84,249.26,-4.46,246.61,-9.13,243.97,-13.8,243.97,-19.86,243.97,-25.99,
        246.6,-30.62,249.24,-35.25,253.98,-37.85,258.73,-40.44,264.98,-40.44,271,-40.44,275.43,
        -37.97,279.85,-35.5,282.29,-31.08,284.72,-26.66,284.72,-20.69,284.72,-19.54,284.65,
        -18.56,284.58,-17.58,284.43,-16.66,250.38,-23.86,276.14,274.11,-22.17,274.11,-27.46,
        271.65,-30.06,269.18,-32.67,264.86,-32.67,260,-32.67,257.26,-29.36,254.51,-26.06,254.51,
        -19.69,254.51,-13.42,257.26,-10.21,260,-7,265.26,-7,268.26,-7,270.46,-8.08,272.65,
        -9.16,273.72,-11.46,283.68,281.74,-5.77,277.06,-2.5,272.39,0.78,265.26,0.78,307.08,
        0.78,298.64,0.78,293.67,-2.7,288.69,-6.18,288.19,-12.34,297.73,298.15,-9.46,300.54,
        -7.96,302.94,-6.47,307.11,-6.47,310.86,-6.47,312.66,-7.62,314.46,-8.77,314.46,-10.9,
        314.46,-12.49,313.42,-13.45,312.38,-14.4,309.53,-15.04,303.16,-16.43,296.4,-17.89,
        293.18,-20.87,289.96,-23.85,289.96,-28.45,289.96,-34.08,294.27,-37.26,298.58,-40.44,
        306.24,-40.44,313.81,-40.44,318.35,-37.3,322.9,-34.16,323.38,-28.58,313.84,313.48,
        -30.83,311.51,-32.01,309.53,-33.2,306,-33.2,302.75,-33.2,301.12,-32.19,299.48,-31.19,
        299.48,-29.35,299.48,-27.83,300.78,-26.88,302.08,-25.93,305.1,-25.23,312.07,-23.71,
        317.96,-22.42,320.98,-19.1,324,-15.79,324,-11.26,324,-5.55,319.57,-2.39,315.13,0.78,
        307.08,0.78,330.3,0,-56.31,340.88,0,355.83,0,338.42,-20.61,355.36,-39.67,367.84,
        348.16,-18.82,348.67,-22.48,368.61,0
    };
    static const QPainterPath name=[]{
        QPainterPath path;
        path.setFillRule(Qt::WindingFill);
        const float *n=numbers;
        QPointF at;
        for (const char *step=steps;*step;++step) {
            switch (*step) {
            case 'M': at={n[0],n[1]};n+=2;path.moveTo(at);break;
            case 'L': at={n[0],n[1]};n+=2;path.lineTo(at);break;
            case 'H': at.setX(*n++);path.lineTo(at);break;
            case 'V': at.setY(*n++);path.lineTo(at);break;
            case 'Q': at={n[2],n[3]};path.quadTo({n[0],n[1]},at);n+=4;break;
            default: path.closeSubpath();
            }
        }
        return path.translated(121,76);
    }();
    drawMark(p,ink,rest);
    p.fillPath(name,ink);
}
// The application icon. Small ones give the mark more of the space, and whole
// pixels around it.
inline QImage appTile(int pixels,bool inset=false) {
    QImage image(pixels,pixels,QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::transparent);
    QPainter p(&image);p.setRenderHint(QPainter::Antialiasing);
    // A Mac leaves a margin around its icons.
    const double edge=inset?pixels*.84375:pixels,margin=(pixels-edge)/2;
    // A Mac rounds every icon. Everywhere else it is square, like the app.
    QPainterPath tile;
    if (inset) tile.addRoundedRect(QRectF(margin,margin,edge,edge),edge*.225,edge*.225);
    else tile.addRect(QRectF(0,0,pixels,pixels));
    p.fillPath(tile,brandInk);
    double size=edge*(pixels<=24?.74:pixels<=32?.68:.625);
    int whole=0;
    if (!inset) {
        whole=qRound(size);
        size=whole-=(pixels-whole)%2;
    }
    p.translate((pixels-size)/2,(pixels-size)/2);p.scale(size/96,size/96);
    drawMark(p,Qt::white,brandBlue,whole);
    p.end();return image;
}
}
