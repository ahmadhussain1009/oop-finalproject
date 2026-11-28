#include "heist.h"

GameException::GameException(const string& msg) : errorMessage(msg) {}

const char* GameException::what() const noexcept {
    return errorMessage.c_str();
}

Entity::Entity() : name("Unknown"), description("None"), inspected(false) {}

Entity::Entity(const string& name, const string& desc)
    : name(name), description(desc), inspected(false) {}

Entity::~Entity() {}

string Entity::getName() const { return name; }
string Entity::getDescription() const { return description; }
bool Entity::isInspected() const { return inspected; }
void Entity::setInspected(bool status) { inspected = status; }

Location::Location() : Entity(), hiddenLetter('_'), letterPosition(0) {}

Location::Location(const string& name, const string& desc)
    : Entity(name, desc), hiddenLetter('_'), letterPosition(0) {}

void Location::setClue(char letter, int pos) {
    hiddenLetter = letter;
    letterPosition = pos;
}

char Location::getHiddenLetter() const { return hiddenLetter; }
int Location::getLetterPosition() const { return letterPosition; }

void Location::displayDetails() const {
    cout << "[Location] " << name << " - " << description;
    if (inspected) {
        cout << " (Searched: Letter '" << hiddenLetter << "' at Pos " << letterPosition << ")";
    }
    cout << endl;
}

Suspect::Suspect() : Entity(), alibi("None"), hiddenLetter('_'), letterPosition(0), isCulprit(false) {}

Suspect::Suspect(const string& name, const string& desc, const string& alibi)
    : Entity(name, desc), alibi(alibi), hiddenLetter('_'), letterPosition(0), isCulprit(false) {}

void Suspect::setClue(char letter, int pos) {
    hiddenLetter = letter;
    letterPosition = pos;
}

void Suspect::setCulprit(bool culprit) { isCulprit = culprit; }
bool Suspect::getCulprit() const { return isCulprit; }
string Suspect::getAlibi() const { return alibi; }
char Suspect::getHiddenLetter() const { return hiddenLetter; }
int Suspect::getLetterPosition() const { return letterPosition; }

void Suspect::displayDetails() const {
    cout << "[Suspect] " << name << " (" << description << ")";
    if (inspected) {
        cout << " - Alibi: \"" << alibi << "\" | Clue: '" << hiddenLetter << "' at Pos " << letterPosition;
    }
    cout << endl;
}
ClueNotebook::ClueNotebook() : cluesFoundCount(0) {
    for (int i = 0; i < WORD1_LEN; i++) discoveredWord1[i] = '_';
    for (int i = 0; i < WORD2_LEN; i++) discoveredWord2[i] = '_';
}

void ClueNotebook::recordLocationClue(char letter, int position) {
    if (position < 1 || position > WORD1_LEN) {
        throw GameException("Invalid Word 1 letter position encountered!");
    }
    if (discoveredWord1[position - 1] == '_') {
        discoveredWord1[position - 1] = letter;
        cluesFoundCount++;
    }
}

void ClueNotebook::recordCharacterClue(char letter, int position) {
    if (position < 1 || position > WORD2_LEN) {
        throw GameException("Invalid Word 2 letter position encountered!");
    }
    if (discoveredWord2[position - 1] == '_') {
        discoveredWord2[position - 1] = letter;
        cluesFoundCount++;
    }
}

void ClueNotebook::displayNotebook() const {
    cout << "\n================ DETECTIVE CLUE NOTEBOOK ================\n";
    cout << "Word 1 (Locations - 7 Letters):  ";
    for (int i = 0; i < WORD1_LEN; i++) {
        cout << discoveredWord1[i] << " ";
    }
    cout << "\nPositions:                       1 2 3 4 5 6 7\n\n";

    cout << "Word 2 (Characters - 8 Letters): ";
    for (int i = 0; i < WORD2_LEN; i++) {
        cout << discoveredWord2[i] << " ";
    }
    cout << "\nPositions:                       1 2 3 4 5 6 7 8\n";
    cout << "Total Clues Collected: " << cluesFoundCount << " / 15\n";
    cout << "=========================================================\n";
}

int ClueNotebook::getCluesFoundCount() const {
    return cluesFoundCount;
}

Character::Character()
    : Entity(), role("Unknown"), nationality("Unknown"), hiddenLetter('_'), letterPosition(0), isSuspect(false), isCulprit(false) {}

Character::Character(const string& role, const string& fullName, const string& nat, const string& desc, bool suspect)
    : Entity(fullName, desc), role(role), nationality(nat), hiddenLetter('_'), letterPosition(0), isSuspect(suspect), isCulprit(false) {}

void Character::setClue(char letter, int pos) {
    hiddenLetter = letter;
    letterPosition = pos;
}

void Character::setCulprit(bool culprit) { isCulprit = culprit; }
string Character::getRole() const { return role; }
string Character::getNationality() const { return nationality; }
char Character::getHiddenLetter() const { return hiddenLetter; }
int Character::getLetterPosition() const { return letterPosition; }
bool Character::getIsSuspect() const { return isSuspect; }
bool Character::getCulprit() const { return isCulprit; }

void Character::displayDetails() const {
    cout << "[" << role << "] " << name << " (" << nationality << ") - " << description;
    if (inspected) {
        if (letterPosition > 0) {
            cout << " | Clue: '" << hiddenLetter << "' at Pos " << letterPosition;
        } else {
            cout << " | Lead Investigator (No hidden letter)";
        }
    }
    cout << endl;
}

HeistGame::HeistGame(const string& dataFile)
    : turnsRemaining(MAX_TURNS), gameOver(false), gameWon(false) {
    for (int i = 0; i < TOTAL_LOCATIONS; i++) locations[i] = nullptr;
    for (int i = 0; i < TOTAL_CHARACTERS; i++) characters[i] = nullptr;
    loadGameData(dataFile);
}

HeistGame::~HeistGame() {
    for (int i = 0; i < TOTAL_LOCATIONS; i++) delete locations[i];
    for (int i = 0; i < TOTAL_CHARACTERS; i++) delete characters[i];
}

string HeistGame::toUpperCase(const string& str) const {
    string res = str;
    for (size_t i = 0; i < res.length(); i++) {
        if (res[i] >= 'a' && res[i] <= 'z') {
            res[i] = res[i] - 'a' + 'A';
        }
    }
    return res;
}

Location* HeistGame::findLocationByName(const string& locName) {
    for (int i = 0; i < TOTAL_LOCATIONS; i++) {
        if (locations[i] != nullptr && locations[i]->getName() == locName) {
            return locations[i];
        }
    }
    return nullptr;
}

Character* HeistGame::findCharacterByRole(const string& roleName) {
    for (int i = 0; i < TOTAL_CHARACTERS; i++) {
        if (characters[i] != nullptr && characters[i]->getRole() == roleName) {
            return characters[i];
        }
    }
    return nullptr;
}

void HeistGame::loadGameData(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        throw GameException("Cannot open game_data.txt!");
    }

    string line;
    string section = "";
    int charIdx = 0;
    int locIdx = 0;
    int culpritCount = 0;
    string culpritLines[TOTAL_SUSPECTS];

    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line[0] == '#') continue;

        if (line == "[CHARACTERS]" || line == "[LOCATIONS]" || line == "[CULPRITS]") {
            section = line;
            continue;
        }

        if (section == "[CHARACTERS]" && charIdx < TOTAL_CHARACTERS) {
            size_t p1 = line.find('|');
            size_t p2 = line.find('|', p1 + 1);
            size_t p3 = line.find('|', p2 + 1);
            string role = line.substr(0, p1);
            string fullName = line.substr(p1 + 1, p2 - p1 - 1);
            string nat = line.substr(p2 + 1, p3 - p2 - 1);
            string desc = line.substr(p3 + 1);
            bool isSus = (role != "Detective" && role != "Business_Owner");
            characters[charIdx++] = new Character(role, fullName, nat, desc, isSus);
        } else if (section == "[LOCATIONS]" && locIdx < TOTAL_LOCATIONS) {
            size_t p1 = line.find('|');
            string locName = line.substr(0, p1);
            string desc = line.substr(p1 + 1);
            locations[locIdx++] = new Location(locName, desc);
        } else if (section == "[CULPRITS]" && line.rfind("CULPRIT|", 0) == 0 && culpritCount < TOTAL_SUSPECTS) {
            culpritLines[culpritCount++] = line;
        }
    }

    if (charIdx != TOTAL_CHARACTERS || locIdx != TOTAL_LOCATIONS || culpritCount == 0) {
        throw GameException("Incomplete sections in game_data.txt!");
    }

    srand(static_cast<unsigned int>(time(0)));
    int chosen = rand() % culpritCount;
    string targetHeader = culpritLines[chosen];

    size_t p1 = targetHeader.find('|');
    size_t p2 = targetHeader.find('|', p1 + 1);
    size_t p3 = targetHeader.find('|', p2 + 1);
    culpritRole = targetHeader.substr(p1 + 1, p2 - p1 - 1);
    secretWord1 = toUpperCase(targetHeader.substr(p2 + 1, p3 - p2 - 1));
    secretWord2 = toUpperCase(targetHeader.substr(p3 + 1));

    Character* culpritPtr = findCharacterByRole(culpritRole);
    if (culpritPtr != nullptr) culpritPtr->setCulprit(true);

    file.clear();
    file.seekg(0);
    bool inSelectedBlock = false;
    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line[0] == '#') continue;

        if (line.rfind("CULPRIT|", 0) == 0) {
            if (inSelectedBlock) break;
            if (line == targetHeader) inSelectedBlock = true;
            continue;
        }

        if (inSelectedBlock) {
            size_t a1 = line.find('|');
            size_t a2 = line.find('|', a1 + 1);
            size_t a3 = line.find('|', a2 + 1);
            string type = line.substr(0, a1);
            string key = line.substr(a1 + 1, a2 - a1 - 1);
            char letter = line[a2 + 1];
            int pos = stoi(line.substr(a3 + 1));

            if (type == "LOC") {
                Location* l = findLocationByName(key);
                if (l != nullptr) l->setClue(letter, pos);
            } else if (type == "CHAR") {
                Character* c = findCharacterByRole(key);
                if (c != nullptr) c->setClue(letter, pos);
            }
        }
    }
    file.close();
}

void HeistGame::displayIntro() const {
    cout << "=========================================================\n";
    cout << "             THE LOCKER HEIST - INVESTIGATION            \n";
    cout << "=========================================================\n";
    cout << "Uncover the 7-letter Word 1 (Locations), 8-letter Word 2 \n";
    cout << "(Characters), and identify the Culprit in " << MAX_TURNS << " turns!\n";
    cout << "=========================================================\n";
}

void HeistGame::searchLocation(int index) {
    if (index < 0 || index >= TOTAL_LOCATIONS) {
        cout << "Invalid location selection!\n";
        return;
    }
    if (locations[index]->isInspected()) {
        cout << "You already searched " << locations[index]->getName() << "!\n";
        return;
    }

    locations[index]->setInspected(true);
    char letter = locations[index]->getHiddenLetter();
    int pos = locations[index]->getLetterPosition();
    notebook.recordLocationClue(letter, pos);
    turnsRemaining--;

    cout << "\n>>> Searched " << locations[index]->getName() << "!\n";
    cout << ">>> Found Word 1 Letter '" << letter << "' at Position " << pos << "!\n";
}

void HeistGame::questionCharacter(int index) {
    if (index < 0 || index >= TOTAL_CHARACTERS) {
        cout << "Invalid character selection!\n";
        return;
    }
    if (characters[index]->isInspected()) {
        cout << "You already questioned " << characters[index]->getName() << "!\n";
        return;
    }

    characters[index]->setInspected(true);
    turnsRemaining--;

    cout << "\n>>> Questioned " << characters[index]->getName()
         << " (" << characters[index]->getRole() << ")!\n";

    int pos = characters[index]->getLetterPosition();
    if (pos > 0) {
        char letter = characters[index]->getHiddenLetter();
        notebook.recordCharacterClue(letter, pos);
        cout << ">>> Found Word 2 Letter '" << letter << "' at Position " << pos << "!\n";
    } else {
        cout << ">>> As Lead Detective, they have no hidden clue letter.\n";
    }
}

void HeistGame::viewAllEntities() const {
    cout << "\n--- MANSION LOCATIONS ---\n";
    for (int i = 0; i < TOTAL_LOCATIONS; i++) {
        Entity* ptr = locations[i];
        cout << (i + 1) << ". ";
        ptr->displayDetails();
    }

    cout << "\n--- CHARACTER ROSTER ---\n";
    for (int i = 0; i < TOTAL_CHARACTERS; i++) {
        Entity* ptr = characters[i];
        cout << (i + 1) << ". ";
        ptr->displayDetails();
    }
}

void HeistGame::makeFinalAccusation() {
    if (notebook.getCluesFoundCount() < 15) {
        cout << "\n[NOTE] You have collected " << notebook.getCluesFoundCount()
             << "/15 clues. Guessing early carries high risk!\n";
    }

    string guessW1, guessW2, guessRole;
    cout << "\n================ FINAL ACCUSATION ================\n";
    cout << "Enter 7-letter Word 1 (Locations): ";
    cin >> guessW1;
    cout << "Enter 8-letter Word 2 (Characters): ";
    cin >> guessW2;
    cout << "Enter Culprit Role (e.g. Guard, Servant, Child, Partner_1, Partner_2, PA, Cook): ";
    cin >> guessRole;

    gameOver = true;
    if (toUpperCase(guessW1) == secretWord1 &&
        toUpperCase(guessW2) == secretWord2 &&
        toUpperCase(guessRole) == toUpperCase(culpritRole)) {
        gameWon = true;
        cout << "\n*** CASE SOLVED! You exposed " << culpritRole << " and cracked the heist! ***\n";
    } else {
        gameWon = false;
        cout << "\n*** CASE FAILED! Wrong accusation — the culprit escaped! ***\n";
        cout << "True Solution -> Word 1: " << secretWord1
             << " | Word 2: " << secretWord2
             << " | Culprit: " << culpritRole << "\n";
    }
}

void HeistGame::run() {
    displayIntro();

    while (!gameOver && turnsRemaining > 0) {
        notebook.displayNotebook();
        cout << "Turns Remaining: " << turnsRemaining << "\n";
        cout << "1. Search a Location (7 locations)\n"
             << "2. Question a Character (9 characters)\n"
             << "3. View All Locations & Characters\n"
             << "4. Make Final Accusation\n"
             << "5. Quit Investigation\n"
             << "Choose action: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter 1-5.\n";
            continue;
        }

        if (choice == 1) {
            for (int i = 0; i < TOTAL_LOCATIONS; i++) {
                cout << (i + 1) << ". " << locations[i]->getName()
                     << (locations[i]->isInspected() ? " [SEARCHED]" : "") << "\n";
            }
            cout << "Select location (1-" << TOTAL_LOCATIONS << "): ";
            int idx;
            cin >> idx;
            searchLocation(idx - 1);
        } else if (choice == 2) {
            for (int i = 0; i < TOTAL_CHARACTERS; i++) {
                cout << (i + 1) << ". " << characters[i]->getRole()
                     << " (" << characters[i]->getName() << ")"
                     << (characters[i]->isInspected() ? " [QUESTIONED]" : "") << "\n";
            }
            cout << "Select character (1-" << TOTAL_CHARACTERS << "): ";
            int idx;
            cin >> idx;
            questionCharacter(idx - 1);
        } else if (choice == 3) {
            viewAllEntities();
        } else if (choice == 4) {
            makeFinalAccusation();
        } else if (choice == 5) {
            cout << "Exiting investigation...\n";
            break;
        } else {
            cout << "Invalid menu option.\n";
        }
    }

    if (!gameOver && turnsRemaining <= 0) {
        cout << "\nOut of turns! The culprit slipped away.\n";
        cout << "Solution -> Word 1: " << secretWord1
             << " | Word 2: " << secretWord2
             << " | Culprit: " << culpritRole << "\n";
    }
}

