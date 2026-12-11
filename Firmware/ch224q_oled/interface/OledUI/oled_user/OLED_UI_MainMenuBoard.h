#ifndef __OLED_MAINMENUBOARD_H
#define __OLED_MAINMENUBOARD_H

#include "debug.h"
#include "OLED_UI.h"

#define     UI_SPEED        10  

extern uint8_t CHIP_Type[];
extern uint8_t CHIP_RAM[];
extern uint8_t CHIP_ROM[];



extern MenuItem UserMainMenuItems[],
SettingsMenuItems[],
AboutMenuItems[],
AboutThisDeviceMenuItems[], 
AboutOLED_UIMenuItems[];

extern MenuPage UserMainMenuPage, 
SettingsMenuPage, 
AboutMenuPage,
AboutThisDeviceMenuPage, 
AboutOLED_UIMenuPage;






#endif
