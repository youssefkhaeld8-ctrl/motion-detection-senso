#include <ESP8266WiFi.h>
#include <ESP_Mail_Client.h>

// WiFi credentials
#define WIFI_SSID "realme 6 Pro"
#define WIFI_PASSWORD "1234556789"

// Pins
#define MOTION_SENSOR_PIN 13  // GPIO13 (D7)
#define BUZZER_PIN 5          // GPIO5 (D1)

// Email credentials
#define SENDER_EMAIL "markmoheb11q@gmail.com"
#define SENDER_PASSWORD "mvqu blsw qmam qujb"  // App Password
#define RECIPIENT_EMAIL "youssefkhaeld8@gmail.com"
#define SMTP_HOST "smtp.gmail.com"
#define SMTP_PORT 587

SMTPSession smtp;

// States
bool motion_detected = false;
bool buzzer_active = false;
unsigned long buzzer_off_time = 0;
unsigned long last_motion_time = 0;

// Function to send email
void gmail_send(String subject, String textMsg) {
  MailClient.networkReconnect(true);
  smtp.debug(1);
  smtp.callback(smtpCallback);

  Session_Config config;
  config.server.host_name = SMTP_HOST;
  config.server.port = SMTP_PORT;
  config.login.email = SENDER_EMAIL;
  config.login.password = SENDER_PASSWORD;
  config.login.user_domain = F("127.0.0.1");

  config.time.ntp_server = F("pool.ntp.org,time.nist.gov");
  config.time.gmt_offset = 3;
  config.time.day_light_offset = 0;

  SMTP_Message message;
  message.sender.name = F("ESP8266");
  message.sender.email = SENDER_EMAIL;
  message.subject = subject;
  message.addRecipient(F("User"), RECIPIENT_EMAIL);
  message.text.content = textMsg;
  message.text.charSet = F("utf-8");

  if (!smtp.connect(&config)) {
    Serial.println("SMTP connection failed");
    return;
  }

  if (!MailClient.sendMail(&smtp, &message)) {
    Serial.println("Email sending failed");
  }
}

// Email callback
void smtpCallback(SMTP_Status status) {
  Serial.println(status.info());
  if (status.success()) {
    Serial.println("Email sent successfully.");
  }
}

// Motion + Buzzer logic
void checkMotionAndBuzzer() {
  int motion_state = digitalRead(MOTION_SENSOR_PIN);

  Serial.print("Motion: ");
  Serial.println(motion_state);

  if (motion_state == HIGH && !motion_detected) {
    motion_detected = true;
    last_motion_time = millis();

    buzzer_off_time = millis() + 1000;
    analogWrite(BUZZER_PIN, 50);
    buzzer_active = true;

    Serial.println("Motion detected! Buzzer ON.");
  }

  if (motion_detected && millis() >= buzzer_off_time && buzzer_active) {
    buzzer_active = false;
    analogWrite(BUZZER_PIN, 0);

    Serial.println("Buzzer OFF.");

    gmail_send("Motion Detected!", "Motion was detected by the sensor.");
  }

  if (motion_state == LOW && motion_detected && (millis() - last_motion_time) > 2000) {
    motion_detected = false;
    Serial.println("Ready for next motion.");
  }
}

void setup() {
  Serial.begin(115200);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(300);
  }

  Serial.println("\nConnected!");
  Serial.println(WiFi.localIP());

  pinMode(MOTION_SENSOR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  Serial.println("System ready.");
}

void loop() {
  checkMotionAndBuzzer();
  delay(100);
}