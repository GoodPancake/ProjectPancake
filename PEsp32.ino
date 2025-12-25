#include <WiFi.h>

// Replace with your network credentials
const char* ssid     = "PANCAKE";
const char* password = "PANCAKE";

// Set web server port number to 80
WiFiServer server(80);

// Variable to store the HTTP request

String header = "fetch('/led/on')";

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>Document</title>
</head>
<style>
  #Controls{
    width: 300px;
    height: 400px;
    background-color: black;
    align-self: left;
  }
</style>
<body>
  <div id= "Controls"> </div>

  <script>
    document.addEventListener("touchstart", e=>{
      fetch('/led/on');
    })
    document.addEventListener("touchend", e=>{
      fetch('/led/off');
    })

  </script>
</body>
</html>
)rawliteral";



// Assign output variables to GPIO pins
const int output26 = 4;


void setup() {
  Serial.begin(115200);
  // Initialize the output variables as outputs
  pinMode(output26, OUTPUT);

  
  // Connect to Wi-Fi network with SSID and password
  Serial.print("Setting AP (Access Point)…");
  // Remove the password parameter, if you want the AP (Access Point) to be open
  WiFi.softAP(ssid, password);

  IPAddress IP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(IP);
  
  server.begin();
}

void loop(){
  WiFiClient client = server.available();   // Listen for LEDoming clients

  if (client) {                             // If a new client connects,
    Serial.println("New Client.");          // print a message out in the serial port
    String currentLine = "";                // make a String to hold LEDoming data from the client
    while (client.connected()) {            // loop while the client's connected
      if (client.available()) {             // if there's bytes to read from the client,
        char c = client.read();             // read a byte, then
        Serial.write(c);                    // print it out the serial monitor
        header += c;
        if (c == '\n') {                    // if the byte is a newline character
          // if the current line is blank, you got two newline characters in a row.
          // that's the end of the client HTTP request, so send a response:
          if (currentLine.length() == 0) {
            // HTTP headers always start with a response code (e.g. HTTP/1.1 200 OK)
            // and a content-type so the client knows what's coming, then a blank line:
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html");
            client.println("Connection: close");
            client.println();
            
            // turns the GPIOs on and off
            while(header.indexOf("/led/on") >= 0){
              digitalWrite(output26, HIGH);
              break;
            }
            while(header.indexOf("/led/off") >= 0){
              digitalWrite(output26, LOW);
              break;
            }



            // Display the HTML web page
            client.println(index_html);

            
            
            // The HTTP response ends with another blank line
            client.println();
            // Break out of the while loop
            break;
          } else { // if you got a newline, then clear currentLine
            currentLine = "";
          }
        } else if (c != '\r') {  // if you got anything else but a carriage return character,
          currentLine += c;      // add it to the end of the currentLine
        }
      }
    }
    // Clear the header variable
    header = "";
    // Close the connection
    client.stop();
    Serial.println("Client disconnected.");
    Serial.println("");
  }
}