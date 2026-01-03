//
// Created by admin on 2025/10/29.
//

#ifndef SENSEVOICEAPP_MAIN_H
#define SENSEVOICEAPP_MAIN_H
#include <string>
#include "sense-voice.h"

std::string inferWavFile(struct sense_voice_context *ctx,
                                        const std::string &wavPath,
                                        bool use_prefix,
                                        bool use_itn);

#endif //SENSEVOICEAPP_MAIN_H
