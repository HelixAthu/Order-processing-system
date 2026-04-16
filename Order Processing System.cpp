#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
#include <cstdlib>

using namespace std;

// Initialize the functions above the main method in a meaningful order
void greetUser();
void mainMenu(double& credits, int& orderNumber, vector<string>& currentOrder, vector<string>& allOrders);
char validateMenuUserChoices (int minValidInput, int maxValidInput, string validatedItem);
char validateYesNoUserChoices ();
bool isValidCreditInput(string creditInput);
double addCredits(double& availableCredits);
void selectPotatoSize(double& credits, int& orderNumber, vector<string>& currentOrder, vector<string>& allOrders);
void addToppings(double& price, vector<string>& currentOrder, double& credits, int& orderNumber, vector<string>& allOrders);
void addExtras(double& price, vector<string>& currentOrder, double& credits, int& orderNumber, vector<string>& allOrders, bool& creditsWereAdded);
void makeTransaction(double& price, vector<string>& currentOrder, double& credits, int& orderNumber, vector<string>& allOrders, bool& creditsWereAdded);
void showPastOrders(vector<string>& currentOrder, double& credits, int& orderNumber, vector<string>& allOrders);


int main()
{
	const int DEFAULT_RETURN_VALUE = 0;
	const double DEFAULT_CREDITS = 0;
	const double FIRST_ORDER_INDEX = 1;
	double credits = DEFAULT_CREDITS;
	int orderNumber = FIRST_ORDER_INDEX;
	vector<string> currentOrder;
	vector<string> allOrders;
	
	mainMenu(credits, orderNumber, currentOrder, allOrders);

	return DEFAULT_RETURN_VALUE;
}


// Function to welcome all users
void greetUser()
{
	cout << "\n------------------------------------------\n";
	cout << "||		HOT POTATO		||\n";
	cout << "------------------------------------------\n";
	cout << "Welcome to our automated ordering system!\nPls select your choice\n";
	cout << "------------------------------------------\n";
}

// Function display main menu
void mainMenu(double& credits, int& orderNumber, vector<string>& currentOrder, vector<string>& allOrders)
{
	const string VALIDATED_ITEM = "choice";
	const int PROGRAM_TERMINATION_SUCCESS_CODE = 0;
	const int MIN_VALID_INPUT = 0;
	const int MAX_VALID_INPUT = 2;
	const int DECIMAL_DEPTH = 2;
	const char ADD_CREDITS = '1';	// User given choice to add credits
	const char NEW_ORDER = '2';	// User given choice to make a new order
	const char EXIT_PROGRAM = '0';	// User given choice to exit the system
	char menuChoice;
	bool invalidChoice = true;

	greetUser();

	cout << fixed << setprecision(DECIMAL_DEPTH);
	cout << "MAIN MENU\n";
	cout << "	1. Add Credits	(current credits = " << credits << ")\n";
	cout << "	2. New Order\n";
	cout << "	0. Exit\n\n";

	menuChoice = validateMenuUserChoices (MIN_VALID_INPUT, MAX_VALID_INPUT, VALIDATED_ITEM);
	
	switch (menuChoice)
	{
		case ADD_CREDITS:
			credits = addCredits(credits);
			break;
		case NEW_ORDER:
			selectPotatoSize(credits, orderNumber, currentOrder, allOrders);
			break;
		case EXIT_PROGRAM:
			cout << "Exiting the program...\n";
			exit(PROGRAM_TERMINATION_SUCCESS_CODE);
	}

	// Re-show the menu if the user hasn't exit
	mainMenu(credits, orderNumber, currentOrder, allOrders);
}




// Function to add credits
double addCredits(double& availableCredits)
{
	const int NO_AMOUNT = 0;
	double currentBalance = availableCredits;
	double reloadAmount;
	double updatedCredits;
	bool invalidAmount = true;

	cout << "\n------------------------------------------\n";
	cout << "Please enter how many credits you would like to add to your balance  [current balance: " << currentBalance << "]\n";

	// Validate the user input
	while (invalidAmount)
	{
		string input;
		cin >> input;

		if (isValidCreditInput(input))
		{
			reloadAmount = stod(input);	// Convert the string type to a double type
			
			if (reloadAmount > NO_AMOUNT)
			{
				invalidAmount = false;
			}
			else
			{
				cout << "Please enter a valid credit amount (greater than 0): ";
			}
		}
		else
		{
			cout << "Please enter a valid credit amount (greater than 0): ";
		}
	}

	updatedCredits = reloadAmount + currentBalance;
	
	cout << "\n------------------------------------------\n";
	cout << "Your new Balance = " << updatedCredits << " credits\n";

	return updatedCredits;
}


// Function to check if the input is a valid floating point number
bool isValidCreditInput(string creditInput)
{
	bool decimalPointFound = false;
	bool validation = true;

	// Check each character in the string
	for (int i = 0; i < creditInput.length(); i++)
	{
		// If a decimal point is found, ensure it's the only one
		if (creditInput[i] == '.')
		{
			if (decimalPointFound)
			{
				validation = false;	// More than one decimal point is invalid
			}
			decimalPointFound = true;
		}
		else if (!isdigit(creditInput[i]))
		{
			validation = false;	// If a character is not a digit and not a decimal point, it's invalid
		}
	}
	
	return validation;
}


// Function to choose the size of potato to order
void selectPotatoSize(double& credits, int& orderNumber, vector<string>& currentOrder, vector<string>& allOrders)
{
	const int MIN_VALID_INPUT = 0;
	const int MAX_VALID_INPUT = 3;
	const int INITIAL_SPOT = 0;	// The first character position number in a string
	const int OFFSET = 1;		// Index used to change between counting numbers(from 1) and array indexes(from 0)
	const int LONG_DECIMAL_LENGTH = 5;
	const int SHORT_DECIMAL_LENGTH = 4;
	const string VALIDATED_ITEM = "choice";
	const string POTATO_SIZES[] = {"Small", "Medium", "Large"};
	const double POTATO_PRICES[] = {5.0, 8.5, 10.25};
	const char DATATYPE_CHANGER = '0';	// Value used to change "char" types to "int" types
	const char EXPENSIVE_CHOICE = '3';	// A user chosen item value in the menu
	const char SHOW_MENU = '0';		// A user chosen value to move to the main menu
	int amountOfChoices = sizeof(POTATO_PRICES)/ sizeof(double);
	int userChosenNumber;
	int arrayNumber;
	int decimalDepth;
	double potatoPrice;
	double price;
	string formatedPotatoPrice;
	string potatoSize;
	char userChoice;
	
	cout <<  "\n------------------------------------------\n";
	cout << "NEW ORDER - Select Size	[Current Balance = " << credits << " credits]\n";
	cout << "\nPlease choose from the following options:\n";
	
	// Print the menu
	for (int i = 0; i < amountOfChoices; i++)
	{
		cout << "\n	" << (i + OFFSET) << ". ";
		cout <<  POTATO_SIZES[i] << "		[" << POTATO_PRICES[i] << " credits]";
	}
	
	cout << "\n	0. Return to Main Menu\n";
	cout <<  "------------------------------------------\n";
	
	userChoice = validateMenuUserChoices (MIN_VALID_INPUT, MAX_VALID_INPUT, VALIDATED_ITEM);
	userChosenNumber = (userChoice - DATATYPE_CHANGER);
	
	if (userChoice == SHOW_MENU)
	{
		// Reset all values to defaults
		currentOrder.clear();
		mainMenu(credits, orderNumber, currentOrder, allOrders);
	}
	else
	{
		// Set the decimal accuracy based on users' choice
		if (userChoice == EXPENSIVE_CHOICE)
		{
			decimalDepth = LONG_DECIMAL_LENGTH;
		}
		else
		{
			decimalDepth = SHORT_DECIMAL_LENGTH;
		}
		
		arrayNumber = userChosenNumber - OFFSET;
		potatoPrice = POTATO_PRICES[arrayNumber];
		formatedPotatoPrice = to_string(potatoPrice).substr(INITIAL_SPOT, decimalDepth);
		
		price += potatoPrice;
		
		potatoSize = POTATO_SIZES[arrayNumber];
		
		cout << "\nYou have selected a " << potatoSize << " baked potato.\n";
		
		currentOrder.push_back("\nORDER NUMBER: " + to_string(orderNumber) + "\n");
		currentOrder.push_back(potatoSize  + " Potato - " + formatedPotatoPrice +  " credits\n");
		orderNumber++;
	}
	
	addToppings(price, currentOrder, credits, orderNumber, allOrders);
}


// Function to add toppings
void addToppings(double& price, vector<string>& currentOrder, double& credits, int& orderNumber, vector<string>& allOrders)
{
	const int MIN_VALID_INPUT = 0;
	const int SPECIAL_FORMATING_ROW = 3;	// A row to be printed in the screen with extra formatting for readability
	const int DECIMAL_DEPTH = 2;
	const int INDEX_OFFSET = 1;		// Index used to change between counting numbers(from 1) and array indexes(from 0)
	const int DEFAULT_PRICE = 0;
	const string VALIDATED_ITEM = "topping";
	const char DATA_TYPE_CHANGER = '0';	// Value to be subtracted by a "char" type to change it to an "int" type
	const char OPEN_MENU_CHOICE = '0';
	bool creditsWereAdded = false;
	char yesNoUserInput;
	char userChoice;
	double toppingPrices[] = {1.00, 0.40, 0.50, 0.75, 1.20, 0.80, 0.40, 1.50};
	string toppings[] = {"Cheese", "Butter", "Garlic Butter", "Beans", "Curry Sauce", "Mushrooms", "Onions", "Extra Cheese"};
	string toppingChoice;
	string toppingChoicePrice;
	string tabSpace;
	int totalToppings = sizeof(toppingPrices) / sizeof(double);
	
	cout << "\n------------------------------------------\n";
	cout << "Please choose from the following toppings (in range 0 - 8)\n";
	
	// Print the toppings Menu
	for (int i = 0; i < totalToppings; i++)
	{
		int rowNumber = i + INDEX_OFFSET;
		
		switch (rowNumber)
		{
			case SPECIAL_FORMATING_ROW:
				tabSpace = "	";
				break;
			default:
				tabSpace = "		";
		}
		
		cout << "	" << rowNumber << ". " << toppings[i] << tabSpace << "[" << toppingPrices[i] << " credits]\n";
	}
	
	cout << "	0. Return to Main Menu\n";
	cout << "------------------------------------------\n";
	
	userChoice = validateMenuUserChoices (MIN_VALID_INPUT, totalToppings, VALIDATED_ITEM);
	
	if (userChoice == OPEN_MENU_CHOICE)
	{
		// Reset all values to their defaults and move to the menu
		price = DEFAULT_PRICE;
		currentOrder.clear();
		orderNumber--;
		mainMenu(credits, orderNumber, currentOrder, allOrders);
	}
				
	for (int i = 0; i < totalToppings; i++)	// Keep track of topping orders
	{
		const int MAX_PRICE_LENGTH = 4;	// Maximum number of integers to be shown in the topping prices
		const int STARTING_PRICE_INDEX = 0;
		int choice = userChoice - DATA_TYPE_CHANGER;	// Converts char type to an int type
		int rowNumber = i + INDEX_OFFSET;
		int chosenArrayIndex = choice - INDEX_OFFSET;
		string chosenTopping;
		
		if (choice == rowNumber)
		{
			// Generate a formatted record for the bill
			toppingChoice = toppings[chosenArrayIndex];
			toppingChoicePrice = to_string(toppingPrices[chosenArrayIndex]).substr(STARTING_PRICE_INDEX, MAX_PRICE_LENGTH);
			chosenTopping = "Topping: " + toppingChoice + " - " + toppingChoicePrice + " credits\n";
			
			price += toppingPrices[chosenArrayIndex];
			
			currentOrder.push_back(chosenTopping);
			
			cout << "\nYou have added " << toppings[chosenArrayIndex] << " to your baked potato. ";
			cout << "\nYour current price is " << price << " credits\n";
		}
	}
	
	cout << "\nWould you like to have additional toppings?\n";
	
	yesNoUserInput = validateYesNoUserChoices();
	
	switch (yesNoUserInput)
	{
		case 'Y':
		case 'y':
			addToppings(price, currentOrder, credits, orderNumber, allOrders);
			break;
	}
	
	cout << "------------------------------------------\n";
	cout << "------------------------------------------\n";
	cout << "Would you like to order anything from the Extras Menu?\n";
	
	yesNoUserInput = validateYesNoUserChoices();
	
	switch (yesNoUserInput)
	{
		case 'Y':
		case 'y':
			addExtras(price, currentOrder, credits, orderNumber, allOrders, creditsWereAdded);
			break;
		case 'N':
		case 'n':
			makeTransaction(price, currentOrder, credits, orderNumber, allOrders, creditsWereAdded);
	}
}


// Function to select extras
void addExtras(double& price, vector<string>& currentOrder, double& credits, int& orderNumber, vector<string>& allOrders, bool& creditsWereAdded)
{
	const int MIN_VALID_INPUT = 0;
	const int INDEX_CHANGER = 1;	// An offset value used to shift between natural numbers(starting with 1) and whole numbers(starting with 0)
	const int FIRST_LONG_ROW_INDEX = 3;	// First appearing row that needs with special formatting
	const int SECOND_LONG_ROW_INDEX = 4;	// Second largest row that needs special formatting
	const int SHORT_ROW_INDEX = 5;		// Shortest row that needs special formatting
	const char DATATYPE_CHANGER = '0';	// A value used to change "char" type numbers to "int" types
	const char RETURN_TO_MENU_CHOICE = '0';
	const double DEFAULT_PRICE = 0;
	const string VALIDATED_ITEM = "extra";
	char yesNoUserInput;
	char userChoice;
	string tabSpace;
	string extras[] = {"Salad Box", "Hot Dog", "Can of Fizzy Drink", "Bottle of water", "Tea", "Coffee"};
	double extrasPrices[] = {1.50, 4.00, 0.50, 0.80, 1.00, 1.20};
	int totalExtras = sizeof(extrasPrices) / sizeof(double);
	
	cout << "\n------------------------------------------\n";
	cout << "Please choose from the following extras (in range " << MIN_VALID_INPUT << " - " << totalExtras << ")\n\n";
	
	for (int i = 0; i < totalExtras; i++)
	{
		switch((i + INDEX_CHANGER)){
			case FIRST_LONG_ROW_INDEX:
			case SECOND_LONG_ROW_INDEX:
				tabSpace = "	";
				break;
			case SHORT_ROW_INDEX:
				tabSpace = "			";
				break;
			default:
				tabSpace = "		";
		}
		cout << "	" << (i + INDEX_CHANGER) << ". " << extras[i] << tabSpace << "[" << extrasPrices[i] << " credits]\n";
	}
	
	cout << "	0. Return to Main Menu\n";
	cout << "\n------------------------------------------\n";
	
	userChoice = validateMenuUserChoices (MIN_VALID_INPUT, totalExtras, VALIDATED_ITEM);
	
	if (userChoice == RETURN_TO_MENU_CHOICE)
	{
		// Reset all values to their defaults and restart the program
		price = DEFAULT_PRICE;
		currentOrder.clear();
		orderNumber--;
		mainMenu(credits, orderNumber, currentOrder, allOrders);
	}
	
	// Keep track of topping orders
	for (int i = 0; i < totalExtras; i++)
	{
		const int MAX_PRICE_LENGTH = 4;	// Maximum number of integers to be shown in the topping prices
		const int STARTING_PRICE_LENGTH = 0;
		int choice = userChoice - DATATYPE_CHANGER;	// Convert the char type to an int type
		int rowNumber = i + INDEX_CHANGER;
		int chosenArrayIndex = choice - INDEX_CHANGER;
		double chosenExtraPrice;
		string chosenExtraTextPrice;
		string chosenExtraName;
		string chosenExtraEntry;
		
		if (choice == rowNumber)
		{
			chosenExtraPrice = extrasPrices[chosenArrayIndex];
			// Format the price as a string
			chosenExtraTextPrice = to_string(chosenExtraPrice).substr(STARTING_PRICE_LENGTH, MAX_PRICE_LENGTH);
			chosenExtraName = extras[chosenArrayIndex];
			// Genrate the final record to be shown in the bill
			chosenExtraEntry = "Extra: " + chosenExtraName + " - " + chosenExtraTextPrice + " credits\n";
			
			price += chosenExtraPrice;
			
			currentOrder.push_back(chosenExtraEntry);	// Keep track of the order
			
			cout << "\nYou have chosen " << extras[chosenArrayIndex] << " to your baked potato.\n";
			cout << "Your current price is: " << price << " credits\n";	// Update the user on their total price so far
		}
	}
	
	cout << "\nWould you like to have additional extras?\n";
	
	yesNoUserInput = validateYesNoUserChoices ();
	
	switch (yesNoUserInput)
	{
		case 'Y':
		case 'y':
			addExtras(price, currentOrder, credits, orderNumber, allOrders, creditsWereAdded);
			break;
		case 'N':
		case 'n':
			// Bill the order
			makeTransaction(price, currentOrder, credits, orderNumber, allOrders, creditsWereAdded);
	}
	
}


// Function to validate Yes/No user input
char validateYesNoUserChoices ()
{
	const int FIRST_LETTER_INDEX = 0;
	const int VALID_LENGTH = 1;
	bool invalidInput = true;
	char validInput;

	do
	{
		string input;

		cout << "Please input 'Y' for yes and 'N' for no: ";
		cin >> input;
		
		bool validSize = (input.length() == VALID_LENGTH);
        	bool validChoice = validSize && (input == "Y" || input == "y" || input == "N" || input == "n");
		
		if (validChoice)
		{
			invalidInput = false;
			validInput = input[FIRST_LETTER_INDEX];
        	}
        	else
		{
			// Print an error and clear the buffer
			cout << "\nInvalid input. Please input 'Y/y' or 'N/n'.\n";
            		cin.clear();
            		cin.ignore();
		}

	}
	while (invalidInput);

	return validInput;
}

// Function to validate all numerical user choices in all menus
char validateMenuUserChoices (int minValidInput, int maxValidInput, string validatedItem)
{
	const int MAX_INPUT_LENGTH = 1;
	const int FIRST_STRING_VALUE = 0;
	const char DATATYPE_CONVERTER = '0';
	bool invalidChoice = true;
	char userChoice;
	
	
	while (invalidChoice)
	{
		cout << "Please choose from the following " << validatedItem << "s (in range " << minValidInput << " - " << maxValidInput << "): ";
		string textUserChoice;
		int intUserChoice;
		cin >> textUserChoice;
		
		bool stringValidation = textUserChoice.length() > MAX_INPUT_LENGTH || !isdigit(textUserChoice[FIRST_STRING_VALUE]);
		
		intUserChoice = textUserChoice[FIRST_STRING_VALUE] - DATATYPE_CONVERTER;	// Convert the char type to an int type
		
		bool intValidation = intUserChoice < minValidInput || intUserChoice > maxValidInput;
		
		bool invalidInput = intValidation || stringValidation;

		if (invalidInput)
		{
			// Clear the buffer
			cin.clear();
			cin.ignore();
			cout << "\nInvalid input, Please enter a valid input (in range " << minValidInput << " to " << maxValidInput << ")\n";
		}
		else
		{
			userChoice = textUserChoice[FIRST_STRING_VALUE];	// Update users' choice to a char type variable	
			invalidChoice = false;
		}
	}
	
	return userChoice;
}


//Function to create the bill
void makeTransaction(double& price, vector<string>& currentOrder, double& credits, int& orderNumber, vector<string>& allOrders, bool& creditsWereAdded)
{
	const int STARTING_PRICE_INDEX = 0;	// First position index of the price
	const int UNIT_PRICE_LENGTH = 4;	// Number of integers in units price
	const int TENS_PRICE_LENGTH = 5; 	// Number of integers in tens price
	const int HUNDREDS_PRICE_LENGTH = 6;	// Number of integers in hundreds price
	const int TENS_PRICE = 10; 
	const int HUNDREDS_PRICE = 100;
	char yesNoUserInput;
	string totalPrice;

	cout << "\n------------------------------------------\n";
	cout << "\n------------------------------------------\n";
	cout << "Available Balance:	" << credits << " credits\n";
	cout << "Oder price:		" << price << " credits";
	
	if (credits < price)
	{
		cout << "\nYou have insufficient credits available\n";
		cout << "You require " << (price - credits) << " credits extra to make the transaction\n";
		cout << "\n------------------------------------------\n";
		
		credits = addCredits(credits);
		creditsWereAdded = true;
		// Print the updated bill
		makeTransaction(price, currentOrder, credits, orderNumber, allOrders, creditsWereAdded);
	}
	else
	{
		if (creditsWereAdded)
		{
			cout << "\n------------------------------------------\n";
			cout << "Would you like to continue processing your order?\n";
			yesNoUserInput = validateYesNoUserChoices();
		
			switch (yesNoUserInput)
			{
				case 'N':
				case 'n':
					// Delete memory the memory on the past order data
					currentOrder.clear();
					orderNumber--;
					mainMenu(credits, orderNumber, currentOrder, allOrders);
					break;
			}
		}
		
		cout << "\nYour transaction was successfull!\n";
		cout << "Thank you! We hope to see you again!\n";
		cout << "------------------------------------------\n";
		
		// Format the price
		if (price < TENS_PRICE)
		{
			totalPrice = to_string(price).substr(STARTING_PRICE_INDEX, UNIT_PRICE_LENGTH);
		}
		else if(price > HUNDREDS_PRICE)
		{
			totalPrice = to_string(price).substr(STARTING_PRICE_INDEX, HUNDREDS_PRICE);
		}
		else
		{
			totalPrice = to_string(price).substr(STARTING_PRICE_INDEX, TENS_PRICE_LENGTH);
		}
		
		currentOrder.push_back("Total Price: " + totalPrice + " credits\n");
		credits = credits - price;
		
		showPastOrders(currentOrder, credits, orderNumber, allOrders);
	}
	
	
}


// Function to show all the recent orders
void showPastOrders(vector<string>& currentOrder, double& credits, int& orderNumber, vector<string>& allOrders)
{
	const int MIN_VALID_INPUT = 1;
	const int MAX_VALID_INPUT = 2;
	const char RECENT_ORDERS_CHOICE = '1';	// User chosen choice to show recent orders
	const char MAIN_MENU_CHOICE = '2';	// User chosen choice to go to the main menu
	const string VALIDATED_ITEM = "choice";

	cout << "\nPlease choose from the below\n";
	cout << "	1. View recent orders\n";
	cout << "	2. Return to main menu\n"; 

	char userChoice = validateMenuUserChoices(MIN_VALID_INPUT, MAX_VALID_INPUT, VALIDATED_ITEM);
		
	if (userChoice == RECENT_ORDERS_CHOICE)
	{
		cout << "\n------------------------------------------\n";
		cout << "\nRECENT ORDERS\n";
		
		// Update the current order to the list of past orders
		for (int i = 0; i < currentOrder.size(); i++)
		{
			allOrders.push_back(currentOrder[i]);
		}
		
		currentOrder.clear();
		
		// Show all orders
		for (int i = 0; i < allOrders.size(); i++)
		{
			cout << allOrders[i];
		}
		
		cout << "\n------------------------------------------\n";
	}
	else if (userChoice == MAIN_MENU_CHOICE)
	{
		cout << "Going to main menu...";
	}

	mainMenu(credits, orderNumber, currentOrder, allOrders);	// Loop the program
}
