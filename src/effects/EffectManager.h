#pragma once

#include <QObject>
#include <QString>
#include <QHash>
#include <QVariant>

namespace aicut::effects {

struct EffectParameters {
    float intensity = 1.0f;
    float radius = 0.0f;
    QVariant customPayload;
};

class EffectManager : public QObject {
    Q_OBJECT
public:
    explicit EffectManager(QObject* parent = nullptr);

    Q_INVOKABLE void registerEffect(const QString& effectId, const QString& shaderPath);
    Q_INVOKABLE void applyEffect(int clipId, const QString& effectId, float intensity = 1.0f);
    
    QString getShaderForEffect(const QString& effectId) const;

signals:
    void effectApplied(int clipId, const QString& effectId);

private:
    QHash<QString, QString> m_effectRegistry; // id -> shader path
    QHash<int, QList<QString>> m_clipEffects; // clipId -> list of effects
};

} // namespace aicut::effects
