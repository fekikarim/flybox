#ifndef ADRESSE_H
#define ADRESSE_H

#include <QStringList>

#include <QMap>

class adresse {
public:
    adresse(const QString& region, const QStringList& ville);

    QString getRegion() const;
    QStringList getVille() const;


private:
    QString region;
    QStringList ville;
};

#endif // ADRESSE_H
