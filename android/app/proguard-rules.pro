# JNI entry points are looked up by their Java class and method names.
-keep class com.mixpractice.studio.** { *; }

# JUCE Android runtime bridge classes invoked from native C++ via JNI.
-keep class com.rmsl.juce.** { *; }

# Preserve all native method names for JNI binding.
-keepclasseswithmembernames,includedescriptorclasses class * {
    native <methods>;
}
