#include "Validator.hpp"
#include <cctype>
#include <iostream>


// Initialize constants to avoid magic numbers and make the code more readable and maintainable
static const int ARRAY_INDEX_CHANGER = 1;
static const int MIN_VALID_OPTION = 1;
static const int INITIAL_ZERO_VALUE = 0;
static const int LETTER_PLACE_CHANGER = 1;
static const int MIN_TEXT_LENGTH = 2;
static const int FIRST_LETTER_INDEX = 0;
static const int NOT_VALID_INDEX = -1;


Validator::Validator() {}


Validator& Validator::getInstance()
{
    static std::unique_ptr<Validator> instance(new Validator());
    return *instance;
}


Validator::~Validator() {}


int Validator::validateChoice(const std::string& input, int maxInputSize, int minInputSize)
{
    if (input.empty()) return NOT_VALID_INDEX;

    // Check each character manually
    bool allDigits = true;
    for (int i = 0; i < input.size(); i++)
    {
        std::unique_ptr<char> c(new char((input)[i]));
        if (!std::isdigit(*c))
        {
            allDigits = false;
            break;
        }
    }

    if (!allDigits)
    {
        return NOT_VALID_INDEX; // invalid if any non-digit found
    }

    // Convert to integer
    int intUserChoice = std::stoi(input);

    // Validate range
    if (intUserChoice >= minInputSize && intUserChoice <= maxInputSize)
    {
        return intUserChoice;
    }

    return NOT_VALID_INDEX;
}



// Orchestrates menu + validation 
int Validator::chosenItem(int maxInputSize, int minInputSize, const std::string& validatingType)
{
    std::string input;

    while (true)
    {
        std::cout << "\nEnter a " << validatingType
            << " [" << minInputSize << " - " << maxInputSize << "]: ";

        std::getline(std::cin, input);

        int choice = this->validateChoice(input, maxInputSize, minInputSize);

        if (choice != NOT_VALID_INDEX) // assume validateChoice returns -1 for invalid input
        {
            return choice;
        }
        else
        {
            std::cout << "Invalid input. Try again.\n";
        }
    }
}


// Get user choice from a list of options, with validation
std::string Validator::showOptionsAndGetChoice(const std::vector<std::string>& options, const std::string& validatingType)
{
    for (int i = 0; i < options.size(); i++) {
        std::cout << "\n" << (i + ARRAY_INDEX_CHANGER) << ". " << (options)[i];
    }

    int choice = chosenItem(options.size(), MIN_VALID_OPTION, validatingType);

    return (options)[choice - ARRAY_INDEX_CHANGER];
}


bool Validator::isValidUserName(const std::string& name)
{
    if (name.empty()) return false;

    std::unique_ptr<int> letterCount(new int(INITIAL_ZERO_VALUE));

    for (int i = 0; i < name.length(); i++)
    {
        std::unique_ptr<char> c(new char(name[i])); // Check if character is a letter 
        if ((*c >= 'A' && *c <= 'Z') || (*c >= 'a' && *c <= 'z'))
        {
            (*letterCount)++;
        }
        else if (*c == '\'')
        { // Apostrophe must be between letters 
            if (i == 0 || i == name.length() - LETTER_PLACE_CHANGER) return false;

            std::unique_ptr<char> before(new char(name[i - LETTER_PLACE_CHANGER]));
            std::unique_ptr<char> after(new char(name[i + LETTER_PLACE_CHANGER]));

            std::unique_ptr<bool> beforeIsLetter(
                new bool(
                    (*before >= 'A' && *before <= 'Z') || (*before >= 'a' && *before <= 'z')
                    )
            );
            std::unique_ptr<bool> afterIsLetter(
                new bool(
                    (*after >= 'A' && *after <= 'Z') || (*after >= 'a' && *after <= 'z')
                    )
            );

            if (!(*beforeIsLetter) || !(*afterIsLetter)) return false;
        }
        else
        {
            return false; // invalid character 
        }
    } // Must have at least 2 letters 
    return (*letterCount >= MIN_TEXT_LENGTH);
}


std::string Validator::getUserNameInput(std::string nameType)
{
    std::unique_ptr<std::string> input(new std::string());

    while (true)
    {
        std::cout << "Enter a " << nameType << ": ";
        std::getline(std::cin, *input);

        if (isValidUserName(*input))
        {
			(*input)[FIRST_LETTER_INDEX] = std::toupper((*input)[FIRST_LETTER_INDEX]);  // Capitalize first letter
            return *input;
        }
        else
        {
            std::cout << "Invalid input. Only letters allowed, apostrophes only inside names, and at least "<< MIN_TEXT_LENGTH << " letters required.\n";
        }
    }
}


std::string Validator::getValidSingleNameInput(std::string nameType)
{
    std::unique_ptr<std::string> input(new std::string());

    while (true)
    {
        std::cout << "Enter a " << nameType << " name: ";
        std::getline(std::cin, *input);

        std::unique_ptr<bool> hasSpace(new bool(false));

        for (int i = 0; i < input->length(); i++)
        {
            std::unique_ptr<char> c(new char((*input)[i]));
            if (*c == ' ' || *c == '\t') {
                *hasSpace = true;
                break;
            }
        }

        if (!input->empty() && !(*hasSpace))
        {
            return *input;   // valid device name
        }
        else
        {
            std::cout << "Invalid input. Cannot contain spaces or tabs.\n";
        }
    }
}
