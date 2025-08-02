#ifndef DISCORD_HANDLER_H
#define DISCORD_HANDLER_H

void connectToWiFi();
void sendMessage(String content);
void sendImage(const uint8_t* imageData, size_t imageSize);

#endif