# ESPHome Component for WeAct Studio 3.7" E-Paper Display


B&W display support WeAct Studio 3.7" 416x240 with UC8253 controller. An ESP32-C3 Supermini board was used for the tests.

## Connection

| Display | ESP32 |
|---------|-------|
| CS      | GPIO0 |
| DC      | GPIO5 |
| BUSY    | GPIO3 |
| RESET   | GPIO2 |
| CLK     | GPIO6 |
| MOSI    | GPIO7 |
| VCC     | 3.3V/5V |
| GND     | GND |

## Usage

```yaml
external_components:
  - source: github://jabib/esphome-weact-3.7-epaper

# Setting SPI
spi:
  clk_pin: 6
  mosi_pin: 7

display:
  - platform: weact_epaper
    cs_pin: 0
    dc_pin: 5
    busy_pin: 3
    reset_pin: 2
    rotation: 0 # rotations: 1 - 90 degrees, 2 - 180, 3 - 270
    update_interval: 30s # display refresh period
```
## Result
![PXL_20260404_203116256](https://github.com/jabib/esphome-weact-3.7-epaper/blob/master/images/PXL_20260404_203116256.jpg)

Repository Link: WeAct https://github.com/WeActStudio/WeActStudio.EpaperModule
