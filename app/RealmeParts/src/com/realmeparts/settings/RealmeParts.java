package com.realmeparts.settings;

import android.app.ActionBar;
import android.os.Bundle;

import androidx.preference.Preference;
import androidx.preference.SwitchPreferenceCompat;

import com.android.settingslib.widget.SettingsBasePreferenceFragment;
import com.realmeparts.settings.util.Utils;
import com.realmeparts.settings.vibration.VibratorStrengthPreference;

public class RealmeParts extends SettingsBasePreferenceFragment {

    @Override
    public void onActivityCreated(Bundle savedInstanceState) {
        super.onActivityCreated(savedInstanceState);
        final ActionBar actionBar = getActivity().getActionBar();
        if (actionBar != null) {
            actionBar.setDisplayHomeAsUpEnabled(true);
        }
    }

    @Override
    public void onCreatePreferences(Bundle savedInstanceState, String rootKey) {
        setPreferencesFromResource(R.xml.realmeparts, rootKey);

        initVibrator();
        initOTG();
    }

    private void initVibrator() {
        VibratorStrengthPreference vib = findPreference("vib_strength");
        if (vib != null) {
            vib.setEnabled(VibratorStrengthPreference.isSupported());
        }
    }

    private void initOTG() {
        SwitchPreferenceCompat sw = findPreference("otg");
        if (sw != null) {
            String path = "/sys/devices/virtual/oplus_chg/usb/otg_switch";
            sw.setEnabled(Utils.fileWritable(path));
            if (Utils.fileWritable(path)) {
                sw.setChecked(Utils.getFileValue(path, "0").equals("1"));
                sw.setOnPreferenceChangeListener((p, v) -> {
                    FileUtils.setValue(path, (Boolean) v ? "1" : "0");
                    return true;
                });
            }
        }
    }
}
