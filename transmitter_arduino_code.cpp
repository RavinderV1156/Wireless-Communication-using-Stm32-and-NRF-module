#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

// CE and CSN pins for the nRF24L01 module
RF24 radio(PB0, PA4);

// Both modules must use the same address to communicate
const byte address[6] = "00001";

// Shared data structure — must match the receiver's definition exactly
struct Data {
  uint16_t throttle;
};

Data data;

void setup() {
  Serial.begin(115200);

  if (!radio.begin()) {
    Serial.println("NRF failed");
    while (1);  // Halt if radio hardware is not detected
  }

  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_MAX);
  radio.stopListening();  // Transmitter does not listen — only sends

  // Start at minimum throttle before any input is received
  data.throttle = 1000;
}

void loop() {
  // Read serial input to adjust throttle: 'w' increases, 's' decreases
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'w') data.throttle += 10;
    if (c == 's') data.throttle -= 10;
  }

  // Clamp throttle within the standard RC PWM range (1000–2000 µs)
  if (data.throttle > 2000) data.throttle = 2000;
  if (data.throttle < 1000) data.throttle = 1000;

  // Transmit the current throttle value to the receiver
  radio.write(&data, sizeof(data));

  Serial.print("Throttle: ");
  Serial.println(data.throttle);

  delay(20);  // Send at ~50 Hz, matching standard RC update rate
}
