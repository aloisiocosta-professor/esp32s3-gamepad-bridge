#include <atomic>
#include <cinttypes>
#include <cstdint>
#include <memory>
#include <system_error>
#include <type_traits>

#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "usb_host.hpp"
#include "xbox_host.hpp"

namespace {
constexpr char TAG[] = "GIP_BRIDGE";
constexpr uint16_t TARGET_VID = 0x11c1;
constexpr uint16_t TARGET_PID = 0x2001;

struct Sample {
    uint32_t sequence;
    uint32_t buttons;
    int player;
    int16_t lx, ly, rx, ry, lt, rt;
};
static_assert(std::is_trivially_copyable_v<Sample>);
}

extern "C" void app_main() {
    ESP_LOGI(TAG, "J03_BOOT version=0.1.0-dev mode=USB_GIP_DIAGNOSTIC rumble=disabled");
    auto samples = xQueueCreate(1, sizeof(Sample));
    if (!samples) {
        ESP_LOGE(TAG, "J03_FAIL queue");
        return;
    }

    // espp::UsbHost owns the USB Host library and its event task.
    espp::UsbHost usb({.log_level = espp::Logger::Verbosity::WARN});
    std::error_code ec;
    if (!usb.initialize(ec)) {
        ESP_LOGE(TAG, "J03_FAIL usb_host: %s", ec.message().c_str());
        vQueueDelete(samples);
        return;
    }

    using Controller = espp::XboxHost::Controller;
    using Axis = espp::GamepadState::Axis;
    std::atomic<uint32_t> sequence{0};
    espp::XboxHost xbox({
        .on_connected = [&](const std::shared_ptr<Controller>& c) {
            const auto& info = c->info();
            const bool target = info.vid == TARGET_VID && info.pid == TARGET_PID;
            ESP_LOGI(TAG, "J03_CONNECTED protocol=%s vid=%04x pid=%04x target=%d player=%d",
                     espp::XboxHost::name(info.protocol), static_cast<unsigned>(info.vid),
                     static_cast<unsigned>(info.pid), static_cast<int>(target), c->player());
        },
        .on_disconnected = [&](const std::shared_ptr<Controller>& c) {
            ESP_LOGI(TAG, "J03_DISCONNECTED vid=%04x pid=%04x player=%d",
                     static_cast<unsigned>(c->info().vid), static_cast<unsigned>(c->info().pid),
                     c->player());
        },
        .on_state = [&](const std::shared_ptr<Controller>& c, const espp::GamepadState& s) {
            // Copy the latest snapshot and return promptly. No rumble output.
            Sample event{sequence.fetch_add(1, std::memory_order_relaxed) + 1,
                         s.buttons, c->player(),
                         s.axis(Axis::LeftX), s.axis(Axis::LeftY),
                         s.axis(Axis::RightX), s.axis(Axis::RightY),
                         s.axis(Axis::LeftTrigger), s.axis(Axis::RightTrigger)};
            xQueueOverwrite(samples, &event);
        },
        .only_on_change = true,
        .log_level = espp::Logger::Verbosity::INFO,
    });
    if (!xbox.initialize(ec)) {
        ESP_LOGE(TAG, "J03_FAIL xbox_host: %s", ec.message().c_str());
        // Keep objects and queue alive in case asynchronous teardown is needed.
        for (;;) vTaskDelay(pdMS_TO_TICKS(1000));
    }

    ESP_LOGI(TAG, "J03_READY uart=115200 host=initialized; waiting for GIP controller");
    for (;;) {
        Sample s{};
        if (xQueueReceive(samples, &s, pdMS_TO_TICKS(5000)) == pdTRUE) {
            ESP_LOGI(TAG, "J03_STATE seq=%" PRIu32 " player=%d buttons=0x%08" PRIx32
                          " lx=%d ly=%d rx=%d ry=%d lt=%d rt=%d",
                     s.sequence, s.player, s.buttons, s.lx, s.ly, s.rx, s.ry, s.lt, s.rt);
        } else {
            ESP_LOGI(TAG, "J03_WAIT");
        }
    }
}
