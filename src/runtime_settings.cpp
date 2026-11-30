#include "runtime_settings.h"

namespace CameraWatchdog {

GlobalSettings makeDefaultGlobalSettings()
{
    GlobalSettings values{};
    copySettingText(values.localHostname, LOCAL_HOSTNAME);
    values.wifiConnectTimeoutMs = WIFI_CONNECT_TIMEOUT_MS;
    values.enableAutomaticSubnetScan = ENABLE_AUTOMATIC_SUBNET_SCAN ? 1 : 0;
    values.discoveryTimeoutMs = DISCOVERY_TIMEOUT_MS;
    values.rediscoveryIntervalMs = REDISCOVERY_INTERVAL_MS;
    values.subnetScanIntervalMs = SUBNET_SCAN_INTERVAL_MS;
    values.emailRetryIntervalMs = EMAIL_RETRY_INTERVAL_MS;
    values.scanConnectTimeoutMs = SCAN_CONNECT_TIMEOUT_MS;
    values.enableCameraAlertLed = ENABLE_CAMERA_ALERT_LED ? 1 : 0;
    values.cameraAlertLedBlinkIntervalMs = CAMERA_ALERT_LED_BLINK_INTERVAL_MS;
    values.statusRefreshIntervalMs = STATUS_REFRESH_INTERVAL_MS;
    values.showDevelopmentDiagnostics = SHOW_DEVELOPMENT_DIAGNOSTICS ? 1 : 0;
    return values;
}

RuntimeSettings makeDefaultRuntimeSettings()
{
    RuntimeSettings values{};
    copySettingText(values.cameraName, CAMERA_NAME);
    copySettingText(values.snapshotProfileMatch, CAMERA_SNAPSHOT_PROFILE_MATCH);
    values.cameraRtspPort = CAMERA_RTSP_PORT;
    values.healthCheckIntervalMs = HEALTH_CHECK_INTERVAL_MS;
    values.startupGraceMs = STARTUP_GRACE_MS;
    values.failuresBeforeRediscovery = FAILURES_BEFORE_REDISCOVERY;
    values.failuresBeforeOffline = FAILURES_BEFORE_OFFLINE;
    values.successesBeforeRecovery = SUCCESSES_BEFORE_RECOVERY;
    values.videoFailuresBeforeAlert = VIDEO_FAILURES_BEFORE_ALERT;
    values.videoFailuresBeforeReboot = VIDEO_FAILURES_BEFORE_REBOOT;
    values.enableOnvifAutoReboot = ENABLE_ONVIF_AUTO_REBOOT ? 1 : 0;
    values.onvifRebootGraceMs = ONVIF_REBOOT_GRACE_MS;
    values.onvifRebootCooldownMs = ONVIF_REBOOT_COOLDOWN_MS;
    values.onvifRebootWindowMs = ONVIF_REBOOT_WINDOW_MS;
    values.maxOnvifRebootAttemptsPerWindow = MAX_ONVIF_REBOOT_ATTEMPTS_PER_WINDOW;
    values.enableEmailAlerts = ENABLE_EMAIL_ALERTS ? 1 : 0;
    values.emailOnIpChange = EMAIL_ON_IP_CHANGE ? 1 : 0;
    values.tcpConnectTimeoutMs = TCP_CONNECT_TIMEOUT_MS;
    values.serviceResponseTimeoutMs = SERVICE_RESPONSE_TIMEOUT_MS;
    values.snapshotHttpTimeoutMs = SNAPSHOT_HTTP_TIMEOUT_MS;
    values.snapshotResolveRetryIntervalMs = SNAPSHOT_RESOLVE_RETRY_INTERVAL_MS;
    values.snapshotFailuresBeforeReresolve = SNAPSHOT_FAILURES_BEFORE_RERESOLVE;
    values.feedMinIntervalMs = FEED_MIN_INTERVAL_MS;
    values.feedTargetCycleMs = FEED_TARGET_CYCLE_MS;
    return values;
}

CameraPatrolSettings makeDefaultCameraPatrolSettings()
{
    CameraPatrolSettings values{};
    for (uint32_t& dwellMs : values.dwellMs) {
        dwellMs = CAMERA_PATROL_DWELL_MS;
    }
    return values;
}

}
