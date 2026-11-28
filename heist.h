#ifndef heist_H
#define heist_H

#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <exception>

using namespace std;

const int TOTAL_CHARACTERS = 9;
const int TOTAL_LOCATIONS = 7;
const int TOTAL_SUSPECTS = 7;
const int WORD1_LEN = 7;
const int WORD2_LEN = 8;
const int MAX_TURNS = 16;

class GameException : public exception {
private:
    string errorMessage;
public:
    GameException(const string& msg);
    virtual const char* what() const noexcept override;
};

class Entity {
protected:
    string name;
    string description;
    bool inspected;

public:
    Entity();
    Entity(const string& name, const string& desc);
    virtual ~Entity();

    string getName() const;
    string getDescription() const;
    bool isInspected() const;
    void setInspected(bool status);

    virtual void displayDetails() const = 0;
};

class Location : public Entity {
private:
    char hiddenLetter;
    int letterPosition;

public:
    Location();
    Location(const string& name, const string& desc);

    void setClue(char letter, int pos);
    char getHiddenLetter() const;
    int getLetterPosition() const;

    void displayDetails() const override;
};

class Suspect : public Entity {
private:
    string alibi;
    char hiddenLetter;
    int letterPosition;
    bool isCulprit;

public:
    Suspect();
    Suspect(const string& name, const string& desc, const string& alibi);

    void setClue(char letter, int pos);
    void setCulprit(bool culprit);
    bool getCulprit() const;
    string getAlibi() const;
    char getHiddenLetter() const;
    int getLetterPosition() const;

    void displayDetails() const override;
};

class Character : public Entity {
private:
    string role;
    string nationality;
    char hiddenLetter;
    int letterPosition;
    bool isSuspect;
    bool isCulprit;

public:
    Character();
    Character(const string& role, const string& fullName, const string& nat, const string& desc, bool suspect);

    void setClue(char letter, int pos);
    void setCulprit(bool culprit);
    string getRole() const;
    string getNationality() const;
    char getHiddenLetter() const;
    int getLetterPosition() const;
    bool getIsSuspect() const;
    bool getCulprit() const;

    void displayDetails() const override;
};

class ClueNotebook {
private:
    char discoveredWord1[WORD1_LEN];
    char discoveredWord2[WORD2_LEN];
    int cluesFoundCount;

public:
    ClueNotebook();

    void recordLocationClue(char letter, int position);
    void recordCharacterClue(char letter, int position);
    void displayNotebook() const;
    int getCluesFoundCount() const;
};

class HeistGame {
private:
    string secretWord1;
    string secretWord2;
    string culpritRole;
    Location* locations[TOTAL_LOCATIONS];
    Character* characters[TOTAL_CHARACTERS];
    ClueNotebook notebook;
    int turnsRemaining;
    bool gameOver;
    bool gameWon;

    void loadGameData(const string& filename);
    string toUpperCase(const string& str) const;
    Location* findLocationByName(const string& locName);
    Character* findCharacterByRole(const string& roleName);

public:
    HeistGame(const string& dataFile);
    ~HeistGame();

    void displayIntro() const;
    void searchLocation(int index);
    void questionCharacter(int index);
    void viewAllEntities() const;
    void makeFinalAccusation();
    void run();
};

#endif
