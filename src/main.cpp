#include <LovyanGFX.hpp>

// ST7789 Display 1 configuration class
class LGFX_Display1 : public lgfx::LGFX_Device {
  lgfx::Panel_ST7789 _panel;
  lgfx::Bus_SPI _bus;

public:
  LGFX_Display1(void) {
    {
      auto cfg = _bus.config();

      cfg.spi_host = SPI2_HOST;
      cfg.spi_mode = 0;
      cfg.freq_write = 40000000;
      cfg.freq_read  = 16000000;
      cfg.spi_3wire  = false;
      cfg.use_lock   = true;
      cfg.dma_channel = 1;

      cfg.pin_sclk = 18;
      cfg.pin_mosi = 23;
      cfg.pin_miso = -1;
      cfg.pin_dc = 2;

      _bus.config(cfg);
    }

    {
      auto cfg = _panel.config();

      cfg.pin_cs  = 5;
      cfg.pin_rst = 4;
      cfg.pin_busy = -1;

      cfg.memory_width  = 240;
      cfg.memory_height = 320;
      cfg.panel_width   = 240;
      cfg.panel_height  = 320;
      cfg.offset_x = 0;
      cfg.offset_y = 0;

      _panel.config(cfg);
    }

    _panel.setBus(&_bus);
    setPanel(&_panel);
  }
};

// ST7789 Display 2 configuration class
class LGFX_Display2 : public lgfx::LGFX_Device {
  lgfx::Panel_ST7789 _panel;
  lgfx::Bus_SPI _bus;

public:
  LGFX_Display2(void) {
    {
      auto cfg = _bus.config();

      cfg.spi_host = SPI2_HOST;  // Same SPI bus as Display1
      cfg.spi_mode = 0;
      cfg.freq_write = 40000000;
      cfg.freq_read  = 16000000;
      cfg.spi_3wire  = false;
      cfg.use_lock   = true;
      cfg.dma_channel = 1;

      cfg.pin_sclk = 18;         // Shared
      cfg.pin_mosi = 23;         // Shared
      cfg.pin_miso = -1;
      cfg.pin_dc = 15;           // Different DC pin

      _bus.config(cfg);
    }

    {
      auto cfg = _panel.config();

      cfg.pin_cs  = 14;          // Different CS pin
      cfg.pin_rst = 12;          // Different RST pin
      cfg.pin_busy = -1;

      cfg.memory_width  = 240;
      cfg.memory_height = 320;
      cfg.panel_width   = 240;
      cfg.panel_height  = 320;
      cfg.offset_x = 0;
      cfg.offset_y = 0;

      _panel.config(cfg);
    }

    _panel.setBus(&_bus);
    setPanel(&_panel);
  }
};

// Instantiate both displays
LGFX_Display1 display1;
LGFX_Display2 display2;

void setup() {
  display1.init();
  display2.init();

  display1.setRotation(0);
  display2.setRotation(0);

  display1.fillScreen(TFT_BLACK);
  display2.fillScreen(TFT_BLACK);

  display1.setTextColor(TFT_GREEN);
  display2.setTextColor(TFT_CYAN);

  display1.setCursor(10, 10);
  display1.println("Display 1");
  display1.println("Odd Numbers");

  display2.setCursor(10, 10);
  display2.println("Display 2");
  display2.println("Even Numbers");
}

void loop() {
  static int counter = 0;

  if (counter % 2 == 1) {
    // Odd number - Display on Display 1
    display1.fillRect(10, 50, 150, 20, TFT_BLACK);
    display1.setCursor(10, 50);
    display1.printf("Odd: %d", counter);
  } else {
    // Even number - Display on Display 2
    display2.fillRect(10, 50, 150, 20, TFT_BLACK);
    display2.setCursor(10, 50);
    display2.printf("Even: %d", counter);
  }

  counter++;
  delay(500);
}
