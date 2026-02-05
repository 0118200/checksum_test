void setup() {
  Serial.begin(9600);
  randomSeed(analogRead(0));  
  delay(1000);
}

void loop() {
  
  uint8_t data[11] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x00, 0x00, 0x0A};
  
  
  data[8] = random(0, 256);  
  data[9] = random(0, 256);  
  
  uint8_t sum = 0;
  for (int i = 0; i < 11; i++) {
    sum += data[i];
  }
  uint8_t checksum = ~sum;
  
  Serial.write(0xAA);                                                                          
  Serial.write(11);                                                                            
  Serial.write(data, 11);                                                                      
  Serial.write(checksum);                                                                      
  Serial.write(0x55);                                                                          
  
  Serial.print("\nSent: ");
  for (int i = 0; i < 11; i++) {
    Serial.print("0x");
    if (data[i] < 0x10) Serial.print("0");
    Serial.print(data[i], HEX);
    Serial.print(" ");
  }
  Serial.print("| Checksum: 0x");
  if (checksum < 0x10) Serial.print("0");
  Serial.println(checksum, HEX);
  
  delay(5000);                                                                 
}