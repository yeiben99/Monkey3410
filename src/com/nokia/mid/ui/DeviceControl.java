package com.nokia.mid.ui;

import port.Lcd;

public class DeviceControl {
    public static void setLights(int num, int level) { Lcd.setLit(level > 0); }
}
