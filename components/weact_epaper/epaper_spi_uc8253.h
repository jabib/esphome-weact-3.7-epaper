#pragma once

#include "../epaper_spi/epaper_spi.h"

namespace esphome::epaper_spi {

/**
 * Shared base for controllers with the UltraChip style command set (UC8151, UC8179, UC8279, SSD2677).
 *
 * It holds the shared commands and the deep-sleep and partial-window handling; the concrete drivers
 * differ in how each refresh is configured and how the image is sent.
 */
class EPaperUltraChip : public EPaperBase {
 public:
  using EPaperBase::EPaperBase;

  // Nothing carries the image across a restart or the controller's deep sleep, so sleep the panel rather than
  // leaving it waiting in standby
  void on_safe_shutdown() override;

 protected:
  static constexpr uint8_t CMD_POWER_OFF = 0x02;
  static constexpr uint8_t CMD_POWER_ON = 0x04;
  static constexpr uint8_t CMD_DEEP_SLEEP = 0x07;
  static constexpr uint8_t CMD_DTM1 = 0x10;
  static constexpr uint8_t CMD_REFRESH = 0x12;
  static constexpr uint8_t CMD_DTM2 = 0x13;
  static constexpr uint8_t CMD_CDI = 0x50;
  static constexpr uint8_t CMD_PARTIAL_WINDOW = 0x90;
  static constexpr uint8_t CMD_PARTIAL_IN = 0x91;
  static constexpr uint8_t CMD_PARTIAL_OUT = 0x92;
  static constexpr uint8_t CMD_CCSET = 0xE0;
  static constexpr uint8_t CMD_TSSET = 0xE5;
  static constexpr uint8_t DEEP_SLEEP_CHECK = 0xA5;

  void deep_sleep() override;
  // Sends the deep-sleep command unconditionally; deep_sleep() skips it while partial updates are in use
  void send_deep_sleep_();
  // Enters partial mode and sets the refresh window; x is rounded out to whole bytes
  virtual void set_partial_window(uint16_t x_start, uint16_t x_end, uint16_t y_start, uint16_t y_end);
};

}  // namespace esphome::epaper_spi

namespace esphome::epaper_spi {

/**
 * Monochrome e-paper displays using the UltraChip UC8253 controller, such as the Good Display GDEY037T03.
 *
 * Buffer layout: 1 bit per pixel, 1=white, 0=black (the base class default).
 *
 * The controller scans offset_height + height gates; when a panel is bonded to the last height of them,
 * every image plane is written for all gates, white outside the visible panel.
 *
 * A full refresh writes the new image to DTM2 and white to DTM1. A partial refresh writes only DTM2
 * and drives the pixels that differ from DTM1, which therefore has to hold the image on the panel:
 * while partial updates are in use it is rewritten after every refresh, in time slices like the
 * image transfer. The panel loses both planes in its own deep sleep, so it then waits in standby
 * between updates instead.
 */
class EPaperUC8253 : public EPaperUltraChip {
 public:
  EPaperUC8253(const char *name, uint16_t width, uint16_t height, const uint8_t *init_sequence,
               size_t init_sequence_length, uint16_t offset_height)
      : EPaperUltraChip(name, width, height, init_sequence, init_sequence_length, DISPLAY_TYPE_BINARY),
        offset_height_(offset_height) {}

 protected:
  bool reset() override;
  bool initialise(bool partial) override;
  bool transfer_data() override;
  void power_on() override;
  void refresh_screen(bool partial) override;
  void power_off() override;
  bool after_refresh() override;

  uint16_t gate_count_() const { return this->offset_height_ + this->height_; }
  // Writes one gate's row of the image, or white for a gate outside the panel or when white is true
  void write_gate_(size_t gate, bool white);
  // Writes one plane in time slices, sending `command` at its first gate; true once all gates are written
  bool write_plane_(uint8_t command, bool white, size_t base);

  uint16_t offset_height_;
};

}  // namespace esphome::epaper_spi
