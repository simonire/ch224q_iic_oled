#include "OLED_UI_MainMenuBoard.h"
#include "OLED_UI_MenuData.h"
#include "OLED_UI.h"

/*此文件用于存放菜单数据。实际上菜单数据可以存放在任何地方，存放于此处是为了规范与代码模块化*/

// ColorMode 是一个在OLED_UI当中定义的bool类型变量，用于控制OLED显示的颜色模式， DARKMODE 为深色模式， LIGHTMOOD 为浅色模式。这里将其引出是为了创建单选框菜单项。
extern bool ColorMode;
extern bool OLED_UI_ShowFps;



uint8_t CHIP_Type[]             = " CH32V305";
uint8_t CHIP_RAM[]              = " RAM:32KB";
uint8_t CHIP_ROM[]              = " ROM:512KB";

uint8_t CHIP_INTERFACE[]        = " IIC";
uint8_t CHIP_IC[]               = " SSD1306";
uint8_t CHIP_DISPALY[]          = " 128x64 OLED";


/***
 *     __      __ .__             .___                 
 *    /  \    /  \|__|  ____    __| _/  ____  __  _  __
 *    \   \/\/   /|  | /    \  / __ |  /  _ \ \ \/ \/ /
 *     \        / |  ||   |  \/ /_/ | (  <_> ) \     / 
 *      \__/\  /  |__||___|  /\____ |  \____/   \/\_/  
 *           \/            \/      \/                  
 */
// 关于窗口的结构体
MenuWindow HPDOnWindow = {
    .General_Width         = 75,                     // 窗口宽度
    .General_Height        = 18,                     // 窗口高度
    .General_WindowType    = WINDOW_ROUNDRECTANGLE,  // 窗口类型
    .General_ContinueTime  = 1.0,                    // 窗口持续时间

    .Text_String           = "HPD 连上!",             // 窗口标题
    .Text_FontSize         = OLED_UI_FONT_12,        // 字高
    .Text_FontSideDistance = 8,                      // 字体距离左侧的距离
    .Text_FontTopDistance  = 2,                      // 字体距离顶部的距离


};

/**
 * @brief 创建HPD已连接窗口
 */
void ShowHPDOnWindow (void) {
    OLED_UI_CreateWindow (&HPDOnWindow);
}





/***
 *        ___                     ______                       
 *       /   |  __  __   _  __   / ____/  __  __   ____   _____
 *      / /| | / / / /  | |/_/  / /_     / / / /  / __ \ / ___/
 *     / ___ |/ /_/ /  _>  <   / __/    / /_/ /  / / / // /__  
 *    /_/  |_|\__,_/  /_/|_|  /_/       \__,_/  /_/ /_/ \___/  
 *                                                             
 */
// 主LOGO移动的结构体
OLED_ChangePoint LogoMove;
// 主LOGO文字移动的结构体
OLED_ChangePoint LogoTextMove;
// welcome文字移动的结构体
OLED_ChangePoint WelcomeTextMove;

extern OLED_ChangePoint OLED_UI_PageStartPoint;

// 设置菜单项的辅助显示函数
void SettingAuxFunc (void) {
    // 在规定位置显示LOGO
    if (fabs (OLED_UI_PageStartPoint.CurrentPoint.X - OLED_UI_PageStartPoint.TargetPoint.X) < 4) {
        LogoMove.TargetPoint.X = 0;
        LogoMove.TargetPoint.Y = 0;
    }
    // 将LOGOTEXT移动到屏幕右侧看不见的地方
    LogoTextMove.TargetPoint.X    = 129;
    LogoTextMove.TargetPoint.Y    = 0;
    // 将Welcome文字移动到屏幕底部看不见的地方
    WelcomeTextMove.TargetPoint.X = 128;
    WelcomeTextMove.TargetPoint.Y = 0;
    ChangePoint (&LogoMove);
    OLED_ShowImageArea (LogoMove.CurrentPoint.X, LogoMove.CurrentPoint.Y, 32, 64, 0, 0, 128, 128, OLED_UI_SettingsLogo);
    ChangePoint (&LogoTextMove);
    OLED_ShowImageArea (LogoTextMove.CurrentPoint.X, LogoTextMove.CurrentPoint.Y, 26, 64, 0, 0, 128, 128, OLED_UI_LOGOTEXT64);
    ChangePoint (&WelcomeTextMove);
    OLED_ShowImageArea (WelcomeTextMove.CurrentPoint.X, WelcomeTextMove.CurrentPoint.Y, 16, 64, 0, 0, 128, 128, OLED_UI_LOGOGithub);
}

// 关于菜单的辅助显示函数
void AboutThisDeviceAuxFunc (void) {
    // 将LOGO移动到屏幕上方看不见的地方
    LogoMove.TargetPoint.X = 0;
    LogoMove.TargetPoint.Y = -80;
    ChangePoint (&LogoMove);
    OLED_ShowImageArea (LogoMove.CurrentPoint.X, LogoMove.CurrentPoint.Y, 32, 64, 0, 0, 128, 128, OLED_UI_SettingsLogo);
    // 在屏幕右侧显示LOGO文字
    if (fabs (OLED_UI_PageStartPoint.CurrentPoint.X - OLED_UI_PageStartPoint.TargetPoint.X) < 4) {
        LogoTextMove.TargetPoint.X = 102;
        LogoTextMove.TargetPoint.Y = 0;
    }
    ChangePoint (&LogoTextMove);
    OLED_ShowImageArea (LogoTextMove.CurrentPoint.X, LogoTextMove.CurrentPoint.Y, 26, 64, 0, 0, 128, 128, OLED_UI_LOGOTEXT64);
}

// 关于OLED UI的辅助显示函数
void AboutOLED_UIAuxFunc (void) {
    // 将LOGO移动到屏幕上方看不见的地方
    LogoMove.TargetPoint.X = 0;
    LogoMove.TargetPoint.Y = -80;
    ChangePoint (&LogoMove);
    OLED_ShowImageArea (LogoMove.CurrentPoint.X, LogoMove.CurrentPoint.Y, 32, 64, 0, 0, 128, 128, OLED_UI_SettingsLogo);
    // 在屏幕右测显示Welcome文字
    if (fabs (OLED_UI_PageStartPoint.CurrentPoint.X - OLED_UI_PageStartPoint.TargetPoint.X) < 4) {
        WelcomeTextMove.TargetPoint.X = 110;
        WelcomeTextMove.TargetPoint.Y = 0;
    }
    ChangePoint (&WelcomeTextMove);
    OLED_ShowImageArea (WelcomeTextMove.CurrentPoint.X, WelcomeTextMove.CurrentPoint.Y, 16, 64, 0, 0, 128, 128, OLED_UI_LOGOGithub);
}

// 主菜单的辅助显示函数
void MainAuxFunc (void) {
    // 不显示
    LogoMove.TargetPoint.X         = -200;
    LogoMove.TargetPoint.Y         = 0;
    LogoMove.CurrentPoint.X        = -200;
    LogoMove.CurrentPoint.Y        = 0;

    LogoTextMove.TargetPoint.X     = 129;
    LogoTextMove.TargetPoint.Y     = 0;
    LogoTextMove.CurrentPoint.X    = 129;
    LogoTextMove.CurrentPoint.Y    = 0;

    WelcomeTextMove.TargetPoint.X  = 128;
    WelcomeTextMove.TargetPoint.Y  = 0;
    WelcomeTextMove.CurrentPoint.X = 128;
    WelcomeTextMove.CurrentPoint.Y = 0;
}





/**
 *       ____ ______   ____   __  ___   ____
 *      /  _//_  __/  / __/  /  |/  /  / __/
 *     _/ /   / /    / _/   / /|_/ /  _\ \
 *    /___/  /_/    /___/  /_/  /_/  /___/
 *
 */
 // 主菜单的菜单数组
MenuItem UserMainMenuItems[] = {

    {.General_item_text   = "HDMI",
     .General_callback    = ShowHPDOnWindow,
     .General_SubMenuPage = NULL,
     .Tiles_Icon          = Image_HDMI
     },
    {.General_item_text   = "DisplayPort",
     .General_callback    = ShowHPDOnWindow,
     .General_SubMenuPage = NULL,
     .Tiles_Icon          = Image_DP
     },
    {.General_item_text   = "MiniDisplayPort",
     .General_callback    = ShowHPDOnWindow,
     .General_SubMenuPage = NULL,
     .Tiles_Icon          = Image_mDP
     },
    {.General_item_text   = "USBC",
     .General_callback    = ShowHPDOnWindow,
     .General_SubMenuPage = NULL,
     .Tiles_Icon          = Image_USBC
     },
    {.General_item_text = "设置", .General_callback = NULL, .General_SubMenuPage = &SettingsMenuPage, .Tiles_Icon = Image_setings},
    {.General_item_text = "关于", .General_callback = NULL, .General_SubMenuPage = &AboutMenuPage, .Tiles_Icon = Image_wchinside},
    {.General_item_text = NULL}, /*最后一项的General_item_text置为NULL，表示该项为分割线*/
};

// 设置菜单项内容数组
MenuItem SettingsMenuItems[] = {
    {.General_item_text = "亮度", .General_callback = BrightnessWindow, .General_SubMenuPage = NULL, .List_BoolRadioBox = NULL},
    {.General_item_text = "黑暗模式", .General_callback = NULL, .General_SubMenuPage = NULL, .List_BoolRadioBox = &ColorMode},
    {.General_item_text = "显示帧率", .General_callback = NULL, .General_SubMenuPage = NULL, .List_BoolRadioBox = NULL},
    {.General_item_text = "BIST", .General_callback = NULL, .General_SubMenuPage = NULL, .List_BoolRadioBox = NULL},
    {.General_item_text = "xxx", .General_callback = NULL, .General_SubMenuPage = NULL, .List_BoolRadioBox = NULL},



    {.General_item_text = "[返回]", .General_callback = OLED_UI_Back, .General_SubMenuPage = NULL, .List_BoolRadioBox = NULL},
    {.General_item_text = NULL}, /*最后一项的General_item_text置为NULL，表示该项为分割线*/
};

// 关于菜单项内容数组
MenuItem AboutMenuItems[] = {

    {.General_item_text = "About 设备",.General_callback = NULL,.General_SubMenuPage = &AboutThisDeviceMenuPage,.List_BoolRadioBox = NULL},
    {.General_item_text = "About UI", .General_callback = NULL, .General_SubMenuPage = &AboutOLED_UIMenuPage, .List_BoolRadioBox = NULL},
    {.General_item_text = "More Demo", .General_callback = NULL, .General_SubMenuPage = &MoreMenuPage, .List_BoolRadioBox = NULL},

   
    {.General_item_text = "[返回]", .General_callback = OLED_UI_Back, .General_SubMenuPage = NULL, .List_BoolRadioBox = NULL},
    {.General_item_text = NULL}, /*最后一项的General_item_text置为NULL，表示该项为分割线*/
};

//关于本设备菜单数组
MenuItem AboutThisDeviceMenuItems[] = {
    {.General_item_text = "-[MCU:]", .General_callback = NULL, .General_SubMenuPage = NULL, .List_BoolRadioBox = NULL},
    {.General_item_text = ((void *)CHIP_Type), .General_callback = NULL, .General_SubMenuPage = NULL, .List_BoolRadioBox = NULL},
    {.General_item_text = ((void *)CHIP_RAM), .General_callback = NULL, .General_SubMenuPage = NULL, .List_BoolRadioBox = NULL},
    {.General_item_text = ((void *)CHIP_ROM), .General_callback = NULL, .General_SubMenuPage = NULL, .List_BoolRadioBox = NULL},

    {.General_item_text = "-[Screen:]", .General_callback = NULL, .General_SubMenuPage = NULL, .List_BoolRadioBox = NULL},
    {.General_item_text = ((void *)CHIP_INTERFACE), .General_callback = NULL, .General_SubMenuPage = NULL, .List_BoolRadioBox = NULL},
    {.General_item_text = ((void *)CHIP_IC), .General_callback = NULL, .General_SubMenuPage = NULL, .List_BoolRadioBox = NULL},
    {.General_item_text = ((void *)CHIP_DISPALY), .General_callback = NULL, .General_SubMenuPage = NULL, .List_BoolRadioBox = NULL},
    
    {.General_item_text = "[返回]", .General_callback = OLED_UI_Back, .General_SubMenuPage = NULL, .List_BoolRadioBox = NULL},
    {.General_item_text = NULL}, /*最后一项的General_item_text置为NULL，表示该项为分割线*/
};

//关于UI菜单数组
MenuItem AboutOLED_UIMenuItems[] = {
    {.General_item_text = "-[Author:]", .General_callback = NULL, .General_SubMenuPage = NULL, .List_BoolRadioBox = NULL},
    {.General_item_text = " lemon_wifi", .General_callback = NULL, .General_SubMenuPage = NULL, .List_BoolRadioBox = NULL},

    {.General_item_text = "-[Adress:]", .General_callback = NULL, .General_SubMenuPage = NULL, .List_BoolRadioBox = NULL},
    {.General_item_text = " https://github.com/simonire", .General_callback = NULL, .General_SubMenuPage = NULL, .List_BoolRadioBox = NULL},

    {.General_item_text = "-[from:]", .General_callback = NULL, .General_SubMenuPage = NULL, .List_BoolRadioBox = NULL},
    {.General_item_text = " https://github.com/bdth-7777777/OLED_UI", .General_callback = NULL, .General_SubMenuPage = NULL, .List_BoolRadioBox = NULL},

    {.General_item_text = "[返回]", .General_callback = OLED_UI_Back, .General_SubMenuPage = NULL, .List_BoolRadioBox = NULL},
    {.General_item_text = NULL}, /*最后一项的General_item_text置为NULL，表示该项为分割线*/
};



/**
 *       ___    ___   _____   ____   ____
 *      / _ \  / _ | / ___/  / __/  / __/
 *     / ___/ / __ |/ (_ /  / _/   _\ \
 *    /_/    /_/ |_|\___/  /___/  /___/
 *
 */

 /*  0级菜单  */
 MenuPage UserMainMenuPage = {
    // 通用属性，必填
    .General_MenuType              = MENU_TYPE_TILES,  // 菜单类型为磁贴类型
    .General_CursorStyle           = NOT_SHOW,         // 光标类型
    .General_FontSize              = OLED_UI_FONT_16,  // 字高
    .General_ParentMenuPage        = NULL,             // 由于这是根菜单，所以父菜单为NULL
    .General_LineSpace             = 5,                // 磁贴间距 单位：像素（对于磁贴类型菜单，此值表示每个磁贴之间的间距，对于列表类型菜单，此值表示行间距）
    .General_MoveStyle             = UNLINEAR,         // 移动方式
    .General_MovingSpeed           = UI_SPEED,            // 动画移动速度(此值根据实际效果调整)
    .General_ShowAuxiliaryFunction = MainAuxFunc,      // 显示辅助函数
    .General_MenuItems             = UserMainMenuItems,    // 菜单项内容数组

    // 特殊属性，根据.General_MenuType的类型选择
    .Tiles_ScreenHeight            = 64,   // 屏幕高度
    .Tiles_ScreenWidth             = 128,  // 屏幕宽度
    .Tiles_TileWidth               = 32,   // 磁贴宽度
    .Tiles_TileHeight              = 32,   // 磁贴高度
};

/*  1级菜单  */
MenuPage SettingsMenuPage = {
  //  通用属性，必填
    .General_MenuType              = MENU_TYPE_LIST, //  菜单类型为列表类型
    .General_CursorStyle           = REVERSE_ROUNDRECTANGLE, //  光标类型为线型
    .General_FontSize              = OLED_UI_FONT_12, //  字高
    .General_ParentMenuPage        = &UserMainMenuPage, //  父菜单为主菜单
    .General_LineSpace             = 4, //  行间距 单位：像素
    .General_MoveStyle             = UNLINEAR, //  移动方式为非线性曲线动画
    .General_MovingSpeed           = SPEED, //  动画移动速度(此值根据实际效果调整)
    .General_ShowAuxiliaryFunction = SettingAuxFunc, //  显示辅助函数
    .General_MenuItems             = SettingsMenuItems, //  菜单项内容数组

  //  特殊属性，根据.General_MenuType的类型选择
    .List_MenuArea                 = {32, 0, 95, 64}, //  列表显示区域
    .List_IfDrawFrame              = false, //  是否显示边框
    .List_IfDrawLinePerfix         = true, //  是否显示行前缀
    .List_StartPointX              = 4, //  列表起始点X坐标
    .List_StartPointY              = 2, //  列表起始点Y坐标
};

/*  1级菜单  */
MenuPage AboutMenuPage = {
  //  通用属性，必填
    .General_MenuType              = MENU_TYPE_LIST, //  菜单类型为列表类型
    .General_CursorStyle           = REVERSE_ROUNDRECTANGLE, //  光标类型为圆角矩形
    .General_FontSize              = OLED_UI_FONT_12, //  字高
    .General_ParentMenuPage        = &UserMainMenuPage, //  父菜单为主菜单
    .General_LineSpace             = 4, //  行间距 单位：像素
    .General_MoveStyle             = UNLINEAR, //  移动方式为非线性曲线动画
    .General_MovingSpeed           = SPEED, //  动画移动速度(此值根据实际效果调整)
    .General_ShowAuxiliaryFunction = NULL, //  显示辅助函数
    .General_MenuItems             = AboutMenuItems, //  菜单项内容数组

  //  特殊属性，根据.General_MenuType的类型选择
    .List_MenuArea                 = {1, 1, 128, 64}, //  列表显示区域
    .List_IfDrawFrame              = false, //  是否显示边框
    .List_IfDrawLinePerfix         = false, //  是否显示行前缀
    .List_StartPointX              = 4, //  列表起始点X坐标
    .List_StartPointY              = 2, //  列表起始点Y坐标

};


/*  关于本机  */
MenuPage AboutThisDeviceMenuPage = {
  //  通用属性，必填
    .General_MenuType              = MENU_TYPE_LIST, //  菜单类型为列表类型
    .General_CursorStyle           = REVERSE_BLOCK, //  光标类型为圆角矩形
    .General_FontSize              = OLED_UI_FONT_12, //  字高
    .General_ParentMenuPage        = &AboutMenuPage, //  父菜单为主菜单
    .General_LineSpace             = 4, //  行间距 单位：像素
    .General_MoveStyle             = UNLINEAR, //  移动方式为非线性曲线动画
    .General_MovingSpeed           = SPEED, //  动画移动速度(此值根据实际效果调整)
    .General_ShowAuxiliaryFunction = AboutThisDeviceAuxFunc, //  显示辅助函数
    .General_MenuItems             = AboutThisDeviceMenuItems, //  菜单项内容数组

  //  特殊属性，根据.General_MenuType的类型选择
    .List_MenuArea                 = {0, 0, 100, 64}, //  列表显示区域
    .List_IfDrawFrame              = false, //  是否显示边框
    .List_IfDrawLinePerfix         = false, //  是否显示行前缀
    .List_StartPointX              = 4, //  列表起始点X坐标
    .List_StartPointY              = 2, //  列表起始点Y坐标
};

/*  关于UI  */
MenuPage AboutOLED_UIMenuPage = {
  //  通用属性，必填
    .General_MenuType              = MENU_TYPE_LIST, //  菜单类型为列表类型
    .General_CursorStyle           = REVERSE_BLOCK, //  光标类型为圆角矩形
    .General_FontSize              = OLED_UI_FONT_12, //  字高
    .General_ParentMenuPage        = &AboutMenuPage, //  父菜单为主菜单
    .General_LineSpace             = 4, //  行间距 单位：像素
    .General_MoveStyle             = UNLINEAR, //  移动方式为非线性曲线动画
    .General_MovingSpeed           = SPEED, //  动画移动速度(此值根据实际效果调整)
    .General_ShowAuxiliaryFunction = AboutOLED_UIAuxFunc, //  显示辅助函数
    .General_MenuItems             = AboutOLED_UIMenuItems, //  菜单项内容数组

  //  特殊属性，根据.General_MenuType的类型选择
    .List_MenuArea                 = {0, 0, 105, 64}, //  列表显示区域
    .List_IfDrawFrame              = false, //  是否显示边框
    .List_IfDrawLinePerfix         = false, //  是否显示行前缀
    .List_StartPointX              = 4, //  列表起始点X坐标
    .List_StartPointY              = 2, //  列表起始点Y坐标
};