#include<iostream>

#include <string>
#include <chrono>
#include <ctime>
#include<Windows.h>

using namespace std;

struct DATEE{
	int seconds, minutes, hours, day, month, year;
};

string dateToString(DATEE date);
unsigned int generateSeal(string text, unsigned int seed_value);
int get_date(DATEE* current_date);
int tamper_entry(string texts[], DATEE dates[], int size, unsigned int actual_seals[], unsigned int prevSeals[], unsigned int seed_value);
int welcome();
int write_diary(string texts[], DATEE dates[], unsigned int actual_seals[], int size, unsigned int seed_value, unsigned int prevSeals[]);
bool verify_diary(string texts[], DATEE dates[],unsigned int seals[], unsigned int actual_seals[],int size, unsigned int seed_value, unsigned int prevSeals[]);

int seed(string texts[], DATEE dates[], unsigned int actual_seals[], int size, unsigned int* seed_value);
int seal(string texts[], DATEE dates[], unsigned int seals[], int size, unsigned int seed_value);
int fullscreen();
int main_menu();
int display_entries(string texts[], DATEE dates[], int size, unsigned int actual_seals[], unsigned int prevSeals[]);
int fill_entries(string texts[], DATEE dates[], unsigned int actual_seals[], int size, unsigned int seed_value);
void credits();
void help();

int fill_entries(string texts[], DATEE dates[], unsigned int actual_seals[], int size, unsigned int seed_value) {
	
	for (int i = 0; i<size; i++){
		get_date(&dates[i]);
	}
	texts[0] = "This is a sealed diary.";
	texts[1] = "This diary is for the purpose of the FOCP assignment.";
	texts[2] = "Each diary entry is saved with the date and time it was created.";
	texts[3] = "Use the menu to write or view diary entries.";
	/* texts[4] = "The diary keeps your notes organized in one place.";
	texts[5] = "You can add a personal note whenever you need to remember something.";
	texts[6] = "Choose the display option to read saved entries.";
	texts[7] = "Every entry has its own date and time.";
	texts[8] = "Keep your thoughts safe in this digital diary.";
	texts[9] = "Thank you for using the diary program."; */

	seal(texts, dates, actual_seals, size, seed_value);

	return 0;
}
/*
Task 4: Effect of Tampering on Chained Seals

If entry 2 is modified without recalculating its seal,
verification detects a seal mismatch at entry 2.

If entry 2 is re-sealed, entry 3 may fail verification
because its previous seal still contains the old seal
of entry 2.

Even if entry 3's previous seal is updated, its current
seal may no longer match because it was originally
calculated using the old previous seal.

This demonstrates how chained checksums help detect
unauthorized modifications.
*/

int tamper_entry(string texts[], DATEE dates[], int size, unsigned int actual_seals[], unsigned int prevSeals[], unsigned int seed_value) {
	int filled_entries_size = 0;
	int  empty_entries = 0;
	int entry_to_add = 0;
	system("cls");

	cout << R"(
			 _____     _     __  __   ____    _____   ____  
			|_   _|   / \   |  \/  | |  _ \  | ____| |  _ \ 
			  | |    / _ \  | |\/| | | |_) | |  _|   | |_) |
			  | |   / ___ \ | |  | | |  __/  | |___  |  _ < 
			  |_|  /_/   \_\|_|  |_| |_|     |_____| |_| \_\

				 _____   _   _   _____   ____   __   __
				| ____| | \ | | |_   _| |  _ \  \ \ / /
				|  _|   |  \| |   | |   | |_) |  \ V / 
				| |___  | |\  |   | |   |  _ <    | |  
				|_____| |_| \_|   |_|   |_| \_\   |_|

			--------------------------------------------------

			You can tamper the entries in the diary by modifying them. Please select the entry you want to modify.
)";
	

	for (int i = 0; i < size; i++) {
		if (texts[i].empty()) {
			empty_entries++;
		}
	}

	filled_entries_size = size - empty_entries;


	if (empty_entries == size) {
		cout << "There are no entries. Please add the entries." << endl;
	}


	if (filled_entries_size > 0) {
		cout << "The following entries are already filled:" << endl;
		for (int i = 0; i < size; i++) {
			if (!(texts[i] == "")) {
				cout << "\nEntry " << i + 1 << ": " << texts[i] << endl;
			}
		}
	}

	cout << "Please enter the number of entries you want to modify (max " << size << ") or press 0 to exit: ";
	cin >> entry_to_add;

	if (entry_to_add == 0) {
		cout << "\nExiting the add entry menu." << endl;
		system("pause");
		return 0;
	}

	if (entry_to_add < 1 || entry_to_add > filled_entries_size) {
		cout << "Invalid entry number. Exiting to main menu." << endl;
		system("pause");
		return 0;
	}

	cout << R"(-----------------------------------------------------------------------------)" << endl;
	char choice;
	string newText;
	cout << "Please enter the text for entry " << entry_to_add << ": ";
	cin.ignore(); // To ignore the newline character left in the buffer
	getline(cin, newText);
	if (newText.empty()) {
		cout << "Entry cannot be empty!" << endl;
		system("pause");
		return 0;
	}
	texts[entry_to_add - 1] = newText;
	cout << "Would you like to recalculate the entry's seal? (y/n) ";
	cin >> choice;
	if (choice == 'y' || choice == 'Y') {
		int index = entry_to_add - 1;
		string combined = dateToString(dates[index]) + texts[index] + to_string(prevSeals[index]);
		actual_seals[index] = generateSeal(combined, seed_value);
		cout << "Entry Seal Recalculated Successfully." << endl;
		if (index + 1 < filled_entries_size) {

			char updateChoice;
			cout << "Update the next entry's previous seal? (y/n): ";
			cin >> updateChoice;

			if (updateChoice == 'y' || updateChoice == 'Y') {
				prevSeals[index + 1] = actual_seals[index];
				cout << "Previous seal link updated." << endl;
			}
		}
	}
	system("pause");
	return 0;
}

int fullscreen() {


	HWND hwnd = GetConsoleWindow();// Get the handle to the console window

	ShowWindow(hwnd, SW_MAXIMIZE); // Maximize the console window


	keybd_event(VK_MENU, 0, 0, 0);        // Press Alt
	keybd_event(VK_RETURN, 0, 0, 0);      // Press Enter

	keybd_event(VK_RETURN, 0, KEYEVENTF_KEYUP, 0); // Release Enter
	keybd_event(VK_MENU, 0, KEYEVENTF_KEYUP, 0);   // Release Alt

	return 0;

}


int get_date(DATEE* current_date) {
	auto now = chrono::system_clock::now();
	time_t time_now = chrono::system_clock::to_time_t(now);

	tm local_time{};
	if (localtime_s(&local_time, &time_now) != 0) {
		return 1;
	}

	current_date->seconds = local_time.tm_sec;
	current_date->minutes = local_time.tm_min;
	current_date->hours = local_time.tm_hour;
	current_date->day = local_time.tm_mday;
	current_date->month = local_time.tm_mon + 1;
	current_date->year = local_time.tm_year + 1900;

	cout << "The current date and time is: " << current_date->day << "/" << current_date->month << "/" << current_date->year << " " << current_date->hours << ":" << current_date->minutes << ":" << current_date->seconds << endl;
	return 0;
}


int welcome() {
	cout << R"(  _____ _               ____             _          _     ____  _                   )" << '\n';
	cout << R"( |_   _| |__   ___     / ___|  ___  __ _| | ___  __| |   |  _ \(_) __ _ _ __ _   _  )" << '\n';
	cout << R"(   | | | '_ \ / _ \    \___ \ / _ \/ _` | |/ _ \/ _` |   | | | | |/ _` | '__| | | | )" << '\n';
	cout << R"(   | | | | | |  __/     ___) |  __/ (_| | |  __/ (_| |   | |_| | | (_| | |  | |_| | )" << '\n';
	cout << R"(   |_| |_| |_|\___|    |____/ \___|\__,_|_|\___|\__,_|   |____/|_|\__,_|_|   \__, | )" << '\n';
	cout << R"(                                                                             |___/  )" << '\n';
	return 0;
}

int write_diary(string texts[], DATEE dates[], unsigned int actual_seals[], int size, unsigned int seed_value, unsigned int prevSeals[]) {

	int filled_entries_size = 0;
	int empty_entries = 0;



	system("cls");
	cout << R"(

	    _       ____     ____         _____    _   _    _____    ____    __   __
	   / \     |  _ \   |  _ \       | ____|  | \ | |  |_   _|  |  _ \   \ \ / /
	  / _ \    | | | |  | | | |      |  _|    |  \| |    | |    | |_) |   \ V / 
	 / ___ \   | |_| |  | |_| |      | |___   | |\  |    | |    |  _ <     | |  
	/_/   \_\  |____/   |____/       |_____|  |_| \_|    |_|    |_| \_\    |_|

	----------------------------------------------------------------------------

	)";





	for (int i = 0; i < size; i++) {
		if (texts[i].empty()) {
			empty_entries++;
		}
	}



	if (empty_entries == size) {
		cout << "There are no entries. Please add the entries." << endl;
	}


	filled_entries_size = size - empty_entries;
	if (filled_entries_size == size) {
		cout << "The diary is full! Cannot add more entries." << endl;
		system("pause");
		return 0;
	}

	if (filled_entries_size > 0) {
		cout << "The following entries are already filled:" << endl;
		for (int i = 0; i < size; i++) {
			if (!(texts[i] == "")) {
				cout << "\nEntry " << i + 1 << ": " << texts[i] << endl;
			}
		}
	}

	int entry_to_add = 0;

	cout << "Please enter the number of entries you want to modify (max " << size << ") or press 0 to exit: ";
	cin >> entry_to_add;

	if (entry_to_add == 0) {
		cout << "\nExiting the add entry menu." << endl;
		system("pause");
		return 0;
	}

	if (entry_to_add < 1 || entry_to_add > size) {
		cout << "Invalid entry number. Exiting to main menu." << endl;
		system("pause");
		return 0;
	}
	if (entry_to_add != filled_entries_size + 1) {
		cout << "Please select entry "
			<< filled_entries_size + 1 << endl;
		system("pause");
		return 0;
	}

	cout << R"(-----------------------------------------------------------------------------)" << endl;

	get_date(&dates[entry_to_add - 1]);

	cout << "Please enter the text for entry " << entry_to_add << ": ";
	cin.ignore(); // To ignore the newline character left in the buffer
	getline(cin, texts[entry_to_add - 1]);

	if (texts[entry_to_add - 1].empty()) {
		cout << "Entry cannot be empty!" << endl;
		system("pause");
		return 0;
	}
	
	int index = entry_to_add - 1;

	if (entry_to_add == 1) {
		prevSeals[index] = 0;
	}
	else {
		prevSeals[index] = actual_seals[index - 1];
	}

	string combined = dateToString(dates[index])
		+ texts[index]
		+ to_string(prevSeals[index]);

	actual_seals[index] = generateSeal(combined, seed_value);

	cout << endl;
	cout << "Entry " << entry_to_add << " has been added/modified successfully." << endl;

	system("pause");

	return 0;
}

bool verify_diary(string texts[], DATEE dates[], unsigned int seals[], unsigned int actual_seals[], int size, unsigned int seed_value, unsigned int prevSeals[]) {

	system("cls");


	cout << R"(

		__     __   _____   ____    ___   _____  __   __
		\ \   / /  | ____| |  _ \  |_ _| |  ___| \ \ / /
		 \ \ / /   |  _|   | |_) |  | |  | |_     \ V / 
		  \ V /    | |___  |  _ <   | |  |  _|     | |  
		   \_/     |_____| |_| \_\ |___| |_|       |_|  

			 ____    ___      _      ____   __   __
			|  _ \  |_ _|    / \    |  _ \  \ \ / /
			| | | |  | |    / _ \   | |_) |  \ V / 
			| |_| |  | |   / ___ \  |  _ <    | |  
			|____/  |___| /_/   \_\ |_| \_\   |_|

		------------------------------------------------

		Verifying the integrity of the diary entries...

)";

	for (int i = 0; i < size; i++) {
		if (texts[i].empty()) break;
		unsigned int expectedPrev = 0;
		if (i > 0)
			expectedPrev = actual_seals[i - 1];
		if (prevSeals[i] != expectedPrev) {
			cout << "Entry " << i + 1 << ": Broken Previous Seal Link!" << endl;
			system("pause");
			return false;
		}
		string combined = dateToString(dates[i]) + texts[i] + to_string(prevSeals[i]);
		seals[i] = generateSeal(combined, seed_value);

		if (seals[i] != actual_seals[i]) {
			cout << "Entry " << i + 1 << ": Seal Mismatch! Tampering detected." << endl;
			system("pause");
			return false;
		}
		cout << "Entry " << i + 1 << " is intact." << endl;
	}
	cout << "\n Diary verification successful!" << endl;
	system("pause");
	return true;
}
int display_entries(string texts[], DATEE dates[], int size, unsigned int actual_seals[], unsigned int prevSeals[]) {
	system("cls");

	int filled_entries_size = 0;

	for (int i = 0; i < size; i++) {
		if (!(texts[i] == "")) {
			filled_entries_size++;
		}
	}

	cout << R"(
  	 ____     ___    ____     ____     _          _       __   __
	|  _ \   |_ _|  / ___|   |  _ \   | |        / \      \ \ / /
	| | | |   | |   \___ \   | |_) |  | |       / _ \      \ V / 
	| |_| |   | |    ___) |  |  __/   | |___   / ___ \      | |  
	|____/   |___|  |____/   |_|      |_____| /_/   \_\     |_|  

	 _____    _   _    _____    ____     ___    _____    ____  
	| ____|  | \ | |  |_   _|  |  _ \   |_ _|  | ____|  / ___| 
	|  _|    |  \| |    | |    | |_) |   | |   |  _|    \___ \ 
	| |___   | |\  |    | |    |  _ <    | |   | |___    ___) |
	|_____|  |_| \_|    |_|    |_| \_\  |___|  |_____|  |____/

      ----------------------------------------------------------------
)";

	cout << "There are " << filled_entries_size << " entries in the diary." << endl;

	cout << "The following entries are filled:" << endl;
	for (int i = 0; i < size; i++) {
		if (!(texts[i] == "")) {
			cout << "\nEntry " << i + 1 << ": Date: " << dates[i].day << " / " << dates[i].month << " / " << dates[i].year << " " << dates[i].hours << ":" << dates[i].minutes << ":" << dates[i].seconds << " -" << endl << "\t" << texts[i] << endl;
			cout << "Previous Seal: " << prevSeals[i] << endl;
			cout << "Current Seal: " << actual_seals[i] << endl;
		}
	}

	system("pause");




	return 0;
}



int seed(string texts[], DATEE dates[], unsigned int actual_seals[], int size, unsigned int* seed_value) {

	system("cls");

	cout << R"(

		  ____     _____     _____     ____  
		 / ___|   | ____|   | ____|   |  _ \ 
		 \___ \   |  _|     |  _|     | | | |
		  ___) |  | |___    | |___    | |_| |
		 |____/   |_____|   |_____|   |____/

		--------------------------------------

)";

	cout << "The seed value used for sealing is: " << *seed_value << endl;
	cout << "This seed value is used to generate unique seals for each diary entry." << endl << endl;
	cout << "\nSeal Generation Demonstration" << endl;
	cout << "Hello: " << generateSeal("Hello", *seed_value) << endl;
	cout << "Hellp: " << generateSeal("Hellp", *seed_value) << endl;
	cout << "hello: " << generateSeal("hello", *seed_value) << endl;
	system("pause");
	return *seed_value;
}

string dateToString(DATEE date) {
	return to_string(date.day) + "/" +
		to_string(date.month) + "/" +
		to_string(date.year) + " " +
		to_string(date.hours) + ":" +
		to_string(date.minutes) + ":" +
		to_string(date.seconds);
}

unsigned int generateSeal(string text, unsigned int seed_value) {
	unsigned int result = 0;

	for (int j = 0; j < text.length(); j++) {
		result += (text[j] * (j + 1)) + seed_value;
	}

	return result;
}

int seal(string texts[], DATEE dates[], unsigned int seals[],int size, unsigned int seed_value) {
	unsigned int previousSeal = 0;
	for (int i = 0; i < size; i++) {
		if (texts[i].empty()) {
			break;
		}
		string combined = dateToString(dates[i])
			+ texts[i]
			+ to_string(previousSeal);
		
		seals[i] = generateSeal(combined, seed_value);
		previousSeal = seals[i];
	}

	return 0;
}

int main_menu() {
	cout << "Welcome to the Diary Management System!" << endl;
	//cout << "Please select an option from the menu below:" << endl;

	cout << "-------------------------------------------------------------------" << endl;
	cout << "Options:\t\t\tDescription" << endl;

	cout << "1. Add Entry\t\t\tAdd a new entry to the diary" << endl;
	cout << "2. Display Entries\t\tDisplay all entries in the diary" << endl;
	cout << "3. Verify Entries\t\tVerify the authenticity of entries" << endl;
	cout << "4. Tamper Entry\t\t\tModify an existing entry" << endl;
	cout << "5. Seed Value\t\t\tDisplay the seed value used for sealing" << endl;
	cout << "6. Exit\t\t\t\tExit the program" << endl;
	cout << "7. Credits\t\t\t\tDisplay credits of the program" << endl;
	cout << "8. Help\t\t\t\tDisplay usage instructions" << endl;

	cout << "-------------------------------------------------------------------" << endl;

	cout << "Enter your choice: ";

	int choice = 0;

	if (!(cin >> choice)) {
		cin.clear(); //resets error flag called failbit
		cin.ignore(10000, '\n'); //removes invalid input
		return 0; // triggers default switch case
	}

	//function to display the main menu
	return choice;
}




int main() {

	fullscreen();

	const int MAX = 10; // Maximum number of entries in the diary
	unsigned int seed_value = 6378 + 1944 + 4654;

	DATEE dates[MAX] = {};
	string texts[MAX] = {};// Array to store the diary entries
	unsigned int seals[MAX] = {};// Array to store the seals for each entry
	unsigned int actual_seals[MAX] = {};// Array to store the previous seals for each entry
	unsigned int prevSeals[MAX] = {};
	int count = 0;
	int main_menu_choice = 0;

	fill_entries(texts, dates, actual_seals, MAX, seed_value);
	
	prevSeals[0] = 0;

	for (int i = 1; i < 4; i++) {
		prevSeals[i] = actual_seals[i - 1];
	}

	while (main_menu_choice != 6) {
		system("cls");
		welcome();


		main_menu_choice = main_menu();
		switch (main_menu_choice) {
		case 1:
			write_diary(texts, dates, actual_seals, MAX, seed_value, prevSeals);
			break;
		case 2:
			display_entries(texts, dates, MAX,actual_seals,prevSeals);
			break;
		case 3:
			verify_diary(texts, dates, seals, actual_seals, MAX, seed_value, prevSeals);
			break;
		case 4:
			tamper_entry(texts, dates, MAX, actual_seals, prevSeals, seed_value);
			break;
		case 5:
			seed(texts, dates, actual_seals, MAX, &seed_value);
			break;
		case 6:
			cout << "Exiting the program. Goodbye!" << endl;
			break;
		case 7:
			credits();
			break;
		case 8:
			help();
			break;
		default:
			cout << "Invalid choice. Please try again." << endl;
			system("pause");
		}
	}
}
void credits() {
	system("cls");
	cout << R"(
      ____ ____  _____ ____ ___ _____ ____
     / ___|  _ \| ____|  _ \_ _|_   _/ ___|
    | |   | |_) |  _| | | | | |  | | \___ \
    | |___|  _ <| |___| |_| | |  | |  ___) |
     \____|_| \_\_____|____/___| |_| |____/

    ------------------------------------------------
    )" << endl;
	cout << "Assignment 2: THE SEALED DIARY " << endl;
	cout << "Detecting Tampering with Chained Checksums" << endl;
	cout << "Course: Fundamentals of Computer Programming " << endl;
	cout << "\nDeveloped By: \n" << endl;
	cout << "1. Shaheer Ahmad Mirza - 586378" << endl;
	cout << "2. Rameen Arjmand - 584654" << endl;
	cout << "3. Hania Nauman - 591944" << endl;
	cout << "\n NUST Islamabad" << endl;
	cout << "\nThank you for using The Sealed Diary!" << endl;
	system("pause");
}

void help() {
	system("cls");
	cout << R"(
     _   _ _____ _     ____
    | | | | ____| |   |  _ \
    | |_| |  _| | |   | |_) |
    |  _  | |___| |___|  __/
    |_| |_|_____|_____|_|

    ------------------------------------------------
    )" << endl;
	cout << "HOW TO USE THE SEALED DIARY\n" << endl;
	cout << "1. Add Entry:" << endl;
	cout << "Add a new entry in sequential order." << endl;
	cout << "Maximum capacity is 10 entries. \n" << endl;

	cout << "2. Display Entries:" << endl;
	cout << "View entries, dates and checksum values.\n" << endl;

	cout << "3. Verify Entries:" << endl;
	cout << "Check entries for tampering and broken links.\n" << endl;

	cout << "4.Tamper Entry:" << endl;
	cout << "Modify an existing entry for testing." << endl;
	cout << "Re-sealing and link modification are optional.\n" << endl;

	cout << "5. Seed Value:" << endl;
	cout << "View the group seed and sample seals.\n" << endl;
	cout << "6. Exit:" << endl;
	cout << "   Close the application.\n" << endl;

	cout << "7. Credits:" << endl;
	cout << "   View developer information.\n" << endl;

	cout << "8. Help:" << endl;
	cout << "   Display these instructions.\n" << endl;

	cout << "NOTE: Entries are stored temporarily in memory." << endl;
	cout << "All changes are lost when the program closes." << endl;

	system("pause");
}