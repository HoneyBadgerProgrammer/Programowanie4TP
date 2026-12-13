Sterowanie diodą LED za pomocą przycisku (Arduino / Tinkercad)

Prosty projekt na platformę Arduino (przetestowany w środowisku Tinkercad), który odczytuje stan cyfrowy z przycisku i na tej podstawie steruje wbudowaną diodą LED na płytce.

Opis działania

Program w pętli głównej sprawdza stan logiczny na pinie cyfrowym 2:
• Stan wysoki (HIGH): Przycisk jest wciśnięty – wbudowana dioda LED (LED_BUILTIN, pin 13) zostaje włączona.
• Stan niski (LOW): Przycisk jest zwolniony – dioda LED gaśnie.

Wymagane komponenty

• 1x Arduino Uno (lub kompatybilna płytka)
• 1x Przycisk chwilowy (Pushbutton)
• 1x Rezystor 10 kΩ (jako rezystor ściągający pull-down)
• Płytka stykowa i przewody połączeniowe

Schemat podłączenia

Ponieważ w kodzie pin przycisku jest skonfigurowany jako zwykłe wejście (pinMode(2, INPUT)), układ wymaga zewnętrznego rezystora ściągającego do masy, aby uniknąć zakłóceń (tzw. stanu nieustalonego).

Element	Pin komponentu	Pin Arduino / Zasilanie
Przycisk
	Nóżka 1	5V
Przycisk
	Nóżka 2	Pin cyfrowy 2 oraz rezystor 10 kΩ
Rezystor 10 kΩ
	Druga nóżka	GND


Kod programu

cpp
int buttonState = 0;

void setup()
{
  pinMode(2, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop()
{
  // Odczytanie stanu przycisku
  buttonState = digitalRead(2);
  
  // Sprawdzenie, czy przycisk jest wciśnięty (stan HIGH)
  if (buttonState == HIGH) {
    // Włączenie diody LED
    digitalWrite(LED_BUILTIN, HIGH);
  } else {
    // Wyłączenie diody LED
    digitalWrite(LED_BUILTIN, LOW);
  }
  
  // Krótkie opóźnienie poprawiające wydajność symulacji
  delay(10); 
}
Używaj kodu z rozwagą.

Uruchomienie

1. Zbuduj układ zgodnie ze schematem powyżej (na fizycznej płytce lub w symulatorze Tinkercad Circuits).
2. Otwórz Arduino IDE lub zakładkę Code (tryb tekstowy) w Tinkercad.
3. Wklej kod i wgraj go na płytkę (lub kliknij Start Simulation).
4. Wciśnij i przytrzymaj przycisk – pomarańczowa dioda L na płytce Arduino powinna się zaświecić.
