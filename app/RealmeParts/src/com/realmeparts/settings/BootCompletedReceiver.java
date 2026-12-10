package com.realmeparts.settings;

import android.content.BroadcastReceiver;
import android.content.Context;
import android.content.Intent;
import android.content.SharedPreferences;
import android.util.Log;

import androidx.preference.PreferenceManager;

import com.realmeparts.settings.vibration.VibratorStrengthPreference;

public class BootCompletedReceiver extends BroadcastReceiver {

    private static final String TAG = "RealmeParts";

    @Override
    public void onReceive(final Context context, Intent intent) {
        VibratorStrengthPreference.restore(context);

        SharedPreferences prefs = PreferenceManager.getDefaultSharedPreferences(context);
        if (prefs.getBoolean("otg", false)) {
            FileUtils.setValue("/sys/devices/virtual/oplus_chg/usb/otg_switch", "1");
        }
    }
}
