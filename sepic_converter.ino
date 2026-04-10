#define PWM_PIN 9

const int TOP      = 199;   // 80kHz
const int DUTY_MIN = 0;     // 0%   → Vout = 0V (MOSFET always OFF)
const int DUTY_MAX = 159;   // 79.9% → Vout ≈ 48V (be careful!)

int currentDuty = 0;

void setup() {
  Serial.begin(9600);
  pinMode(PWM_PIN, OUTPUT);

  TCCR1A = (1 << COM1A1) | (1 << WGM11);
  TCCR1B = (1 << WGM13)  | (1 << WGM12) | (1 << CS10);
  ICR1   = TOP;
  OCR1A  = currentDuty;
  

  Serial.println("=========================================");
  Serial.println("  SEPIC Converter | Group 07 | BUET");
  Serial.println("  80kHz PWM | Duty: 0% to 80%");
  Serial.println("=========================================");
  Serial.println("  Type duty cycle % and press Enter");
  Serial.println("  Example: type 50 → 50% duty cycle");
  Serial.println("  Type 'min' → 0%");
  Serial.println("  Type 'max' → 80%");
  Serial.println("  Type 'r'   → print current status");
  Serial.println("=========================================");
  Serial.println("  ⚠ WARNING:");
  Serial.println("  Above 65% → Vout exceeds 22V");
  Serial.println("  Above 75% → Vout exceeds 36V");
  Serial.println("  Make sure components are rated for it");
  Serial.println("=========================================");
  printStatus();
}

void loop() {

  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();

    if (input == "min") {
      currentDuty = DUTY_MIN;
      OCR1A = currentDuty;
      Serial.println(">> Set to MINIMUM (0%)");
      printStatus();
    }

    else if (input == "max") {
      currentDuty = DUTY_MAX;
      OCR1A = currentDuty;
      Serial.println(">> Set to MAXIMUM (80%)");
      printStatus();
    }

    else if (input == "r") {
      printStatus();
    }

    else {
      int percent = input.toInt();

      if (percent < 0 || (percent <= 0 && input != "0")) {
        Serial.println("!! Invalid input. Type 0 to 80");
      }
      else if (percent > 80) {
        Serial.println("!! Maximum allowed is 80%");
        Serial.println("   Type a number between 0 and 80");
      }
      else {
        // Convert % to OCR1A
        // OCR1A = (percent / 100) x TOP
        int newDuty = (int)((float)percent / 100.0 * (float)TOP);
        newDuty = constrain(newDuty, DUTY_MIN, DUTY_MAX);

        currentDuty = newDuty;
        OCR1A = currentDuty;
        printStatus();
      }
    }
  }
}

void printStatus() {
  float D       = (float)currentDuty / (float)TOP;
  float dutyPct = D * 100.0;
  float Vout    = 0.0;

  // Avoid division by zero at D=1
  if (D < 0.99) {
    Vout = 12.0 * D / (1.0 - D);
  }
  Vout = constrain(Vout, 0.0, 99.0);

  Serial.println("-----------------------------------------");
  Serial.print("  OCR1A    : "); Serial.println(currentDuty);
  Serial.print("  Duty     : "); Serial.print(dutyPct, 1); Serial.println("%");
  Serial.print("  Est.Vout : "); Serial.print(Vout, 2);    Serial.println(" V");
  Serial.println("-----------------------------------------");
}
