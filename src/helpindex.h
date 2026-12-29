#pragma once
#include <QString>

namespace nova {
// Search only the bundled guides. No session or clipboard data is indexed.
// With a guide in `language`, that one is searched first. The English guides
// know more, so they answer what it does not cover.
QString searchGuides(const QString &query,const QString &language="en");
// The passages of one bundled guide section, titled like "Teams · Recording archive", or empty.
QString guideSection(const QString &title);
}
