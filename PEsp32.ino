#include <WiFi.h>

// Replace with your network credentials
const char* ssid     = "PANCAKE";
const char* password = "PANCAKE";

// Set web server port number to 80
WiFiServer server(80);

// Variable to store the HTTP request

String header;

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>Document</title>
</head>
<style>
 
  
  #Forwards{
    width: 200px;
    height: 400px;
    background-color: rgb(0, 0, 0);
    align-self: left;
  }
  #Backwards{
    width: 200px;
    height: 400px;
    background-color: red;
    align-self: left;
  }
</style>
<body>
  <div id= "Forwards"></div>
  <br>
  <br>
  <br>
  <br>
  <div id="Backwards"></div>

  <script>
    const forwards = document.getElementById("Forwards");
    const backwards = document.getElementById("Backwards");

    // goes forwards when touched
    forwards.addEventListener("touchstart", e=>{
      e.preventDefault(); //prevenmt default behavior like scrolling
      fetch('/forwards/on'); //fetches the command to move forwards
      
    })
    forwards.addEventListener("touchend", e=>{
      fetch('/forwards/off'); //stops moving forwards
      
    })
    //goes backwards when touched
    backwards.addEventListener("touchstart", e=>{
      e.preventDefault();
      fetch('/backwards/on'); // fetches the command to move backwards
      
    })
    backwards.addEventListener("touchend", e=>{
      fetch('/backwards/off'); // stops moving backwards
      
    })

  </script>
</body>
</html>
)rawliteral";



// Assign output variables to GPIO pin
char output4 = 4;
char output5 = 5;


void setup() {
  Serial.begin(115200);
  // Initialize the output variables as outputs
  pinMode(output4, OUTPUT);
  pinMode(output5, OUTPUT);
  digitalWrite(output4,LOW);
  digitalWrite(output5,LOW);

  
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
            if(header.indexOf("/forwards/on") >= 0){
              digitalWrite(output4, HIGH);
              break;
            }
            if(header.indexOf("/forwards/off") >= 0){
              digitalWrite(output4, LOW);
              break;
            }

            if(header.indexOf("/backwards/on") >= 0){
              digitalWrite(output5, HIGH);
              break;
            }
            if(header.indexOf("/backwards/off") >= 0){
              digitalWrite(output5, LOW);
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
