#pragma once

#include "esphome/core/component.h"
#include "esphome/components/display/display_buffer.h"
#include "epaper_spi_uc8253.h"

namespace esphome::weact_epaper {

/**
 * Driver definition for the 3.7-inch WeAct display using the Good Display
 * GDEY037T03 panel and its UltraChip UC8253 controller.
 *
 * The panel is monochrome, 240 x 416 pixels, and supports full and partial
 * refreshes.  The initialization sequence is the UC8253 panel-setting reset
 * sequence used by GxEPD2_370_GDEY037T03.
 */
class WeActEPaper : public epaper_spi::EPaperUC8253 {
 public:
  static constexpr uint16_t WIDTH = 240;
  static constexpr uint16_t HEIGHT = 416;
  static constexpr uint16_t OFFSET_HEIGHT = 0;

  WeActEPaper()
      : EPaperUC8253("GDEY037T03", WIDTH, HEIGHT, INIT_SEQUENCE, sizeof(INIT_SEQUENCE), OFFSET_HEIGHT) {}

 protected:
  // UC8253 panel-setting command: reset controller state before the driver
  // applies the operational 0x1F, 0x0D setting before a refresh.
  static constexpr uint8_t INIT_SEQUENCE[] = {
      0x00,  // Panel setting
      0x02,  // Two data bytes
      0x1E, 0x0D,
  };
};

}  // namespace esphome::weact_epaper
