#include "adresse.h"

adresse::adresse(const QString& region, const QStringList& ville)
    : region(region), ville(ville) {}

QString adresse::getRegion() const {
    return region;
}

QStringList adresse::getVille() const {
    return ville;
}
