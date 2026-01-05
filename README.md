# ESP32 Core Platform

## Day 1 Status
- ESP32 boots and connects to Wi-Fi
- Sends heartbeat POST every 30 seconds
- Backend/Webhook receives JSON successfully

## Heartbeat Payload
{
  "device": "ESP32",
  "status": "alive"
}

## Serial Output
HTTP Response Code: 200
