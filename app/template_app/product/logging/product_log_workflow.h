#ifndef TEMPLATE_APP_PRODUCT_LOG_WORKFLOW_H
#define TEMPLATE_APP_PRODUCT_LOG_WORKFLOW_H

#include <QString>

class ProductLogWorkflow final {
public:
    static bool openLogDirectory(QString* errorMessage = nullptr);
    static bool exportLogs(const QString& targetDirPath, QString* errorMessage = nullptr);
    static void cleanupOldLogs(int retentionDays);
};

#endif // TEMPLATE_APP_PRODUCT_LOG_WORKFLOW_H
