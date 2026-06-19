#pragma once

#include <QVulkanInstance>
#include <QObject>
#include <memory>

namespace aicut::render {

class VulkanContext : public QObject {
    Q_OBJECT
public:
    static VulkanContext& instance();
    
    bool initialize();

private:
    VulkanContext() = default;
    ~VulkanContext() = default;

    bool m_isInitialized = false;
};

} // namespace aicut::render
