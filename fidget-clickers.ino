#include <Keyboard.h>

#if defined(ARDUINO_ARCH_RP2040)
constexpr uint8_t PIN_KEY =
    D1;  // Pad D1 = GPIO27 on XIAO RP2040; use D7 if wired to GPIO1
#else
constexpr uint8_t PIN_KEY = 1;
#endif

constexpr unsigned long DEBOUNCE_MS = 40;
constexpr unsigned long COOLDOWN_MS = 250;

#if defined(ARDUINO_ARCH_RP2040)
static const char* PHRASES[] = {
    "Running on iced coffee, vibes, and mild sarcasm.\n",
    "My smile is customer-facing. My thoughts are not.\n",
    "I am not a morning person, I am a coffee person.\n",
    "I have a lot on my plate, and none of it is snacks.\n",
    "Be right back, pretending to look busy.\n",
    "Hold on, let me overthink this real quick.\n",
    "I am just a girl standing in front of a phone, hoping it goes to "
    "voicemail.\n",
    "Per my last smile, please read the room.\n",
    "Currently accepting applications for someone to answer this phone.\n",
    "My patience is like my iced coffee: mostly ice.\n",
    "I did not choose the front desk life, the front desk life chose me.\n",
    "Not every day is good, but there is iced coffee in every day.\n",
    "That sounds like a problem for 5:01 PM me.\n",
    "Sending good vibes because I am out of patience.\n",
    "If you need me, I will be staring at this screen until lunch.\n",
    "I am smiling because I am polite, not because this makes sense.\n",
    "Plot twist: I actually do not know what is going on either.\n",
    "Mentally, I am already on the weekend.\n",
    "I put the pro in procrastinating.\n",
    "May your coffee be strong and your inbox be empty.\n",
    "Just smile and wave until it is lunch.\n",
    "I do not know who needs to hear this, but I am clocking out mentally.\n",
    "If I had a dollar for every time I said happy to help, I would be on a "
    "beach.\n",
    "Out of office mentally, sitting right here physically.\n",
    "My favorite sound is the phone not ringing.\n",
    "No thoughts, just hold music.\n",
    "Today's forecast: 99% chance of needing a sweet treat.\n",
    "Deep breaths. Only a few more hours until sweatpants.\n",
};
#else
static const char* const PHRASES[] = {
    "D'oh!\n",
    "Trying is the first step towards failure.\n",
    "All hobbies suck, but if you keep at it, you might find at the end "
    "that "
    "you've managed to kill some precious time.\n",
    "Getting out of jury duty is easy. The trick is to say you're "
    "prejudiced "
    "against all races.\n",
    "Just because I don't care doesn't mean I don't understand.\n",
    "If you don't like your job, you don't strike! You just go in and do "
    "everything really half-assed.\n",
    "It's so simple to be wise. Just think of something stupid to say and "
    "then "
    "don't say it.\n",
    "It takes two to lie: one to lie and one to listen.\n",
    "To alcohol! The cause of-and solution to-all of life's problems.\n",
    "I have three kids and no money. Why can't I have no kids and three "
    "money?\n",
    "In gratitude, I present you this offering of cookies and milk. If you "
    "want me to eat them for you, give me no sign. Thy will be done.\n",
    "Every time I learn something new, it pushes some old stuff out of my "
    "brain.\n",
    "Remember, honey, we're disobeying an unjust law here. We're patriots, "
    "like all those people in jail.\n",
    "Five days? But I'm mad now! I'd kill you if I had my gun.\n",
    "They got chairs with wheels, machines that breathe for you... I've "
    "been a "
    "sucker my whole life using my own body!\n",
    "To start, press any key. Where's the 'Any' key? I see Esc, Ctrl, and "
    "Pig-Up. There doesn't seem to be any 'Any' key!\n",
    "Can't murder now, eating.\n",
    "Well, I hope you've learned your lesson, Lisa: never help anyone.\n",
    "The key to parenting is: don't overthink it. Because overthinking "
    "leads "
    "to... What were we talking about?\n",
    "Weaseling out of things is important to learn. It's what separates us "
    "from the animals! Except the weasel.\n",
    "You don't win friends with salad.\n",
};
#endif
constexpr size_t PHRASE_COUNT = sizeof(PHRASES) / sizeof(PHRASES[0]);

bool last_reading = HIGH;
bool stable_state = HIGH;
unsigned long last_edge_ms = 0;
unsigned long last_fire_ms = 0;
size_t phrase_idx = 0;

void setup() {
  pinMode(PIN_KEY, INPUT_PULLUP);
  Keyboard.begin();
}

// Tune these for Windows HID reliability (start here, then tighten if desired)
constexpr unsigned long CHAR_DELAY_MS = 20;  // gap between characters
constexpr unsigned long SHIFT_DELAY_MS =
    4;  // settle time around Shift transitions

bool isShiftedAscii(char c) {
  if (c >= 'A' && c <= 'Z') return true;
  switch (c) {
    case '!':
    case '@':
    case '#':
    case '$':
    case '%':
    case '^':
    case '&':
    case '*':
    case '(':
    case ')':
    case '_':
    case '+':
    case '{':
    case '}':
    case '|':
    case ':':
    case '"':
    case '<':
    case '>':
    case '?':
    case '~':
      return true;
    default:
      return false;
  }
}

void typeMacro(const char* text) {
  if (!text) return;

  for (const char* p = text; *p != '\0'; ++p) {
    const unsigned char c = static_cast<unsigned char>(*p);

    if (c == '\r')
      continue;  // normalize CRLF so Windows doesn't get double enters

    if (c == '\n') {
      Keyboard.write(KEY_RETURN);
      delay(CHAR_DELAY_MS * 2);
      continue;
    }

    const bool shifted = isShiftedAscii(static_cast<char>(c));
    if (shifted) {
      Keyboard.press(KEY_LEFT_SHIFT);
      delay(SHIFT_DELAY_MS);
    }

    Keyboard.write(c);

    if (shifted) {
      delay(SHIFT_DELAY_MS);
      Keyboard.release(KEY_LEFT_SHIFT);
    }

    delay(CHAR_DELAY_MS);
  }

  Keyboard.releaseAll();
}

void loop() {
  const bool reading = digitalRead(PIN_KEY);
  const unsigned long now = millis();

  if (reading != last_reading) {
    last_edge_ms = now;
    last_reading = reading;
  }

  if ((now - last_edge_ms) >= DEBOUNCE_MS && reading != stable_state) {
    stable_state = reading;

    if (stable_state == LOW && (now - last_fire_ms) >= COOLDOWN_MS) {
      typeMacro(PHRASES[phrase_idx]);
      phrase_idx = (phrase_idx + 1) % PHRASE_COUNT;
      last_fire_ms = millis();  // use post-typing time so cooldown starts after
                                // macro finishes
    }
  }
}