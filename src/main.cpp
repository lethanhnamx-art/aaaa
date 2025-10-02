#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>


const char* ssid = "minh";      
const char* password = "03122004";  
String apiKey = "CNFSR1I8MHDAAAFC";   


#define DHTPIN 4       
#define DHTTYPE DHT11  

DHT dht(DHTPIN, DHTTYPE);



void setup() {
  Serial.begin(9600);
  delay(100);


  dht.begin();

  // Kết nối WiFi
  Serial.println();
  Serial.print("Connecting ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("WiFi Connected!");
  Serial.print("IP Address");
  Serial.println(WiFi.localIP());
}

void loop() {
  delay(2000);
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature(); 


  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Failed to read censor DHT11!");
    return;
  }
  
  Serial.print("Nhiet do: ");
  Serial.print(temperature);
  Serial.print(" °C\t");
  Serial.print("Do am: ");
  Serial.print(humidity);
  Serial.println(" %");

  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    
    String url = "http://api.thingspeak.com/update?api_key=" + apiKey +
                 "&field1=" + String(temperature, 2) +
                 "&field2=" + String(humidity, 2);

    http.begin(url);
    int httpCode = http.GET();

    if (httpCode > 0) {
      String payload = http.getString();
      Serial.println("HTTP Code: " + String(httpCode));
      Serial.println("Payload: " + payload);
    } else {
      Serial.println("Failed to request HTTP.");
    }
    http.end();
  } else {
    Serial.println("WiFi disconnected.");
  }

}