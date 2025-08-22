#pragma once
#include <QString>
#include <QVector>
#include <QRegularExpression>
#include <functional>

class translateSQL
{
public:
    translateSQL();

    enum DictionaryType {
        oracleToPostgres = 1,
        postgresToOracle = 2
    };

    // Основной API (сохранён)
    QString translateString(QString &input, DictionaryType dictType);

private:
    struct Rule {
        QRegularExpression pattern;                                   // что ищем
        std::function<QString(const QRegularExpressionMatch&)> repl;   // как заменяем
        QString name;                                                  // для отладки/логов
    };

    // Наборы правил
    QVector<Rule> rulesO2P_;
    QVector<Rule> rulesP2O_;

    // Примитивные утилиты парсинга аргсписков вида "a, b(c,d), 'x,y'"
    static QStringList splitTopLevelArgs(const QString &args);
    static bool fmtHasTimeTokens(const QString &fmt); // HH / MI / SS
    static QString decodeToCase(const QString &inside); // тело DECODE(...) → CASE ...
    static QString trimmed(QString s) { return s.trimmed(); }

    // Применить одно правило ко всей строке за один проход
    static QString applyRule(const QString &in, const Rule &rule);
};

