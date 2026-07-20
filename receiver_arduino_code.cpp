#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

// CE and CSN pins for the nRF24L01 module
RF24 radio(PB0, PA4);

// Both modules must use the same address to communicate
const byte address[6] = "00001";

// Shared data structure — must match the transmitter's definition exactly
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

  // Open pipe 0 for reading on the shared address
  radio.openReadingPipe(0, address);
  radio.setPALevel(RF24_PA_MAX);
  radio.startListening();  // NOTE: was radio.s+tartListening() — typo fixed
}

void loop() {
  if (radio.available()) {
    // Read incoming packet into the data struct
    radio.read(&data, sizeof(data));
    Serial.println(data.throttle);
  } else {
    // Default to minimum throttle when no signal is received (failsafe)
    data.throttle = 1000;
  }
}
