#pragma once

#ifndef LGFX_USE_V1
#define LGFX_USE_V1
#endif

#include <LovyanGFX.hpp>

/* BOE GV035HV0-Q01 3.5-inch IPS panel with an ILI9488 controller. */
class Panel_ILI9488_BOE : public lgfx::Panel_ILI9488
{
  public:
    Panel_ILI9488_BOE()
    {
      _cfg.invert = true;
    }

  protected:
    uint8_t getMadCtl(uint8_t rotation) const override
    {
      /* The BOE landscape scan needs the controller's MX bit in addition
       * to LovyanGFX's normal rotation table. */
      return static_cast<uint8_t>(lgfx::Panel_ILI9488::getMadCtl(rotation) ^ 0x40);
    }

    const uint8_t* getInitCommands(uint8_t listno) const override
    {
      static constexpr uint8_t list0[] = {
          0x00, CMD_INIT_DELAY, 120,  // Allow the panel to settle after hardware reset.
          0xC0, 2, 0x0D, 0x0D,
          0xC1, 1, 0x45,
          0xC5, 3, 0x00, 0x4B, 0x80,
          0xB1, 1, 0xA0,
          0xB4, 1, 0x02,
          0x36, 1, 0xF8,
          0x3A, 1, 0x66,
          0x21, 0,
          0xE9, 1, 0x00,
          0xF7, 4, 0xA9, 0x51, 0x2C, 0x82,
          0xE0, 15, 0x00, 0x07, 0x0C, 0x05, 0x13, 0x09, 0x36, 0xAA,
                     0x46, 0x09, 0x10, 0x0D, 0x1A, 0x1E, 0x0F,
          0xE1, 15, 0x00, 0x20, 0x23, 0x04, 0x10, 0x06, 0x37, 0x56,
                     0x49, 0x04, 0x0C, 0x0A, 0x33, 0x37, 0x0F,
          0x11, CMD_INIT_DELAY, 120,
          0x29, CMD_INIT_DELAY, 20,
          0xFF, 0xFF,
      };

      return listno == 0 ? list0 : nullptr;
    }
};
