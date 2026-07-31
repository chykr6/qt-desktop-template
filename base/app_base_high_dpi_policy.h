#ifndef APP_BASE_HIGH_DPI_POLICY_H
#define APP_BASE_HIGH_DPI_POLICY_H

#include <Qt>

class AppBaseHighDpiPolicy final {
public:
    static void applyBeforeApplication();
    static Qt::HighDpiScaleFactorRoundingPolicy scaleFactorRoundingPolicy();
};

#endif // APP_BASE_HIGH_DPI_POLICY_H
