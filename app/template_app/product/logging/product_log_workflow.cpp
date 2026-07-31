#include "product_log_workflow.h"

#include "base/app_base_file_logger.h"

QString ProductLogWorkflow::currentLogPath() {
    return AppBaseFileLogger::currentLogFilePath();
}
