#include "EffectManager.h"
#include <QDebug>

namespace aicut::effects {

EffectManager::EffectManager(QObject* parent) : QObject(parent) {
    // Register some default built-in effects mapping to dummy shaders
    registerEffect("blur_gaussian", ":/shaders/blur.frag");
    registerEffect("color_correction", ":/shaders/color_correction.frag");
    registerEffect("glitch_rgb", ":/shaders/glitch.frag");
}

void EffectManager::registerEffect(const QString& effectId, const QString& shaderPath) {
    m_effectRegistry.insert(effectId, shaderPath);
    qDebug() << "Registered effect:" << effectId << "at path:" << shaderPath;
}

void EffectManager::applyEffect(int clipId, const QString& effectId, float intensity) {
    if (!m_effectRegistry.contains(effectId)) {
        qWarning() << "Attempted to apply unknown effect:" << effectId;
        return;
    }

    m_clipEffects[clipId].append(effectId);
    qInfo() << "Applied effect" << effectId << "to clip" << clipId << "with intensity" << intensity;
    emit effectApplied(clipId, effectId);
}

QString EffectManager::getShaderForEffect(const QString& effectId) const {
    return m_effectRegistry.value(effectId, QString());
}

} // namespace aicut::effects
