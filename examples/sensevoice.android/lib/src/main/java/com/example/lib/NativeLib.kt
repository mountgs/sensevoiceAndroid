package com.example.lib

import android.os.Build
import android.util.Log
import java.io.File
import kotlin.text.contains
private const val LOG_TAG = "NativeLib"
object NativeLib {
    init {
        Log.d(LOG_TAG, "Primary ABI: ${Build.SUPPORTED_ABIS[0]}")
        var loadVfpv4 = false
        var loadV8fp16 = false
        if (isArmEabiV7a()) {
            // armeabi-v7a needs runtime detection support
            val cpuInfo = cpuInfo()
            cpuInfo?.let {
                Log.d(LOG_TAG, "CPU info: $cpuInfo")
                if (cpuInfo.contains("vfpv4")) {
                    Log.d(LOG_TAG, "CPU supports vfpv4")
                    loadVfpv4 = true
                }
            }
        } else if (isArmEabiV8a()) {
            // ARMv8.2a needs runtime detection support
            val cpuInfo = cpuInfo()
            cpuInfo?.let {
                Log.d(LOG_TAG, "CPU info: $cpuInfo")
                if (cpuInfo.contains("fphp")) {
                    Log.d(LOG_TAG, "CPU supports fp16 arithmetic")
                    loadV8fp16 = true
                }
            }
        }

        if (loadVfpv4) {
            Log.d(LOG_TAG, "Loading libsensevoice_vfpv4.so")
            System.loadLibrary("sensevoice_vfpv4")
        } else if (loadV8fp16) {
            Log.d(LOG_TAG, "Loading libsensevoice_v8fp16_va.so")
            System.loadLibrary("sensevoice_v8fp16_va")
        } else {
            Log.d(LOG_TAG, "Loading libsensevoice.so")
            System.loadLibrary("sensevoice")
        }
    }

    external fun newContext(modelPath: String): Long
    external fun inferWavFile(
        handle: Long,
        wavPath: String,
        nThreads: Int = 1,
        language: String = "auto",
        useITN: Boolean = true,
        usePrefix: Boolean = true
    ): String
    external fun freeContext(handle: Long)
}
private fun isArmEabiV7a(): Boolean {
    return Build.SUPPORTED_ABIS[0].equals("armeabi-v7a")
}

private fun isArmEabiV8a(): Boolean {
    return Build.SUPPORTED_ABIS[0].equals("arm64-v8a")
}
private fun cpuInfo(): String? {
    return try {
        File("/proc/cpuinfo").inputStream().bufferedReader().use {
            it.readText()
        }
    } catch (e: Exception) {
        Log.w(LOG_TAG, "Couldn't read /proc/cpuinfo", e)
        null
    }
}