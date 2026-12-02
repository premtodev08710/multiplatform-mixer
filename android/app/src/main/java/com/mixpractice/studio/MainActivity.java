package com.mixpractice.studio;

import android.os.Bundle;
import android.util.Log;
import com.rmsl.juce.JuceActivity;

/**
 * Main Android Activity for Mix Practice Studio.
 * Extends JuceActivity to integrate natively with JUCE.
 */
public class MainActivity extends JuceActivity {
    private static final String TAG = "MixPracticeActivity";

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        Log.d(TAG, "MainActivity onCreate - triggering telemetry check-in");

        // Report install & active user telemetry directly in background thread
        TelemetryHelper.reportAppLaunchAsync(this);

    }

    @Override
    protected void onResume() {
        super.onResume();
        AdMobHelper.onResume(this);
    }

    @Override
    protected void onPause() {
        AdMobHelper.onPause();
        super.onPause();
    }

    @Override
    protected void onDestroy() {
        AdMobHelper.onDestroy(this);
        super.onDestroy();
    }
}
