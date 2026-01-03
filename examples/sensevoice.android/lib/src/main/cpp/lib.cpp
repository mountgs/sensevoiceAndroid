#include <jni.h>
#include <stdlib.h>
#include <string.h>
#include "sense-voice/csrc/sense-voice.h"
#include "sense-voice/csrc/common.h"   // 里面有 load_wav_file
#include "main.h"

#ifdef __cplusplus
extern "C" {
#endif

// 把 main() 里的参数硬编码成结构体
typedef struct {
    const char *model;
    const char *wav;
    int n_threads;
    const char *language;
    bool use_itn;
    bool use_prefix;
} InferParams;

/* ---------- 一次性加载模型 ---------- */
//extern "C"
//JNIEXPORT jlong JNICALL
//Java_com_example_lib_NativeLib_newContext(
//        JNIEnv *env, jobject ,
//        jstring modelPath) {
//    const char *model = (*env).GetStringUTFChars(modelPath, NULL);
//    struct sense_voice_context_params cparams = sense_voice_context_default_params();
//    cparams.use_gpu    = false;      // Android 先用 CPU
//    cparams.use_itn    = true;       // 固定打开
//    cparams.flash_attn = false;
//
//    struct sense_voice_context *ctx =
//            sense_voice_small_init_from_file_with_params(model, cparams);
//    ctx->language_id = sense_voice_lang_id("auto");
//    (*env).ReleaseStringUTFChars(modelPath, model);
//    return (jlong) ctx;
//}
//
///* ---------- 识别 WAV 文件 ---------- */
//extern "C"
//JNIEXPORT jstring JNICALL
//Java_com_example_lib_NativeLib_inferWavFile(
//        JNIEnv *env, jobject,
//        jlong handle,
//        jstring wavPath,
//        jint nThreads,
//        jstring language,
//        jboolean useITN,
//        jboolean usePrefix) {
//
//    auto *ctx = (struct sense_voice_context *) handle;
//    const char *wav   = (*env).GetStringUTFChars(wavPath, NULL);
//auto text = inferWavFile(ctx,std::string(wav),usePrefix,useITN);
//    return (*env).NewStringUTF(text.c_str());
//}
//
///* ---------- 释放 ---------- */
//extern "C"
//JNIEXPORT void JNICALL
//Java_com_example_lib_NativeLib_freeContext(
//        JNIEnv *env, jobject, jlong handle) {
//    sense_voice_free((struct sense_voice_context *) handle);
//}


extern "C"
JNIEXPORT jlong JNICALL
Java_com_example_lib_NativeLib_newContext(JNIEnv *env, jobject thiz, jstring modelPath) {
    const char *model = (*env).GetStringUTFChars(modelPath, NULL);
    struct sense_voice_context_params cparams = sense_voice_context_default_params();
    cparams.use_gpu = false;      // Android 先用 CPU
    cparams.use_itn = true;       // 固定打开
    cparams.flash_attn = false;

    struct sense_voice_context *ctx =
            sense_voice_small_init_from_file_with_params(model, cparams);
    ctx->language_id = sense_voice_lang_id("auto");
    (*env).ReleaseStringUTFChars(modelPath, model);
    return (jlong) ctx;
}
extern "C"
JNIEXPORT jstring JNICALL
Java_com_example_lib_NativeLib_inferWavFile(JNIEnv *env, jobject thiz, jlong handle,
                                            jstring wavPath, jint n_threads, jstring language,
                                            jboolean useITN, jboolean usePrefix) {
    auto *ctx = (struct sense_voice_context *) handle;
    const char *wav = (*env).GetStringUTFChars(wavPath, NULL);
    auto text = inferWavFile(ctx, std::string(wav), usePrefix, useITN);
    return (*env).NewStringUTF(text.c_str());
}
extern "C"
JNIEXPORT void JNICALL
Java_com_example_lib_NativeLib_freeContext(JNIEnv *env, jobject thiz, jlong handle) {
    sense_voice_free((struct sense_voice_context *) handle);
}
#ifdef __cplusplus
}
#endif
