#include<iostream>

#include <string>
#include <chrono>
#include <ctime>
#include<Windows.h>

using namespace std;

struct DATEE{
	int seconds, minutes, hours, day, month, year;
};

int get_date(DATEE* current_date);
int tamper_entry(string texts[], DATEE dates[], int size);
int welcome();
int write_diary(string texts[], DATEE dates[], unsigned int actual_seals[], int size, unsigned int seed_value);
int verify_diary(string texts[], DATEE dates[], unsigned int seals[], unsigned int actual_seals[], int size, unsigned int seed_value);

int seed(string texts[], DATEE dates[], unsigned int actual_seals[], int size, unsigned int* seed_value);
int seal(string texts[], DATEE dates[], unsigned int seals[], int size, unsigned int seed_value);
int fullscreen();
int main_menu();
int display_entries(string texts[], DATEE dates[], int size);
int fill_entries(string texts[], DATEE dates[], unsigned int actual_seals[], int size, unsigned int seed_value);

int fill_entries(string texts[], DATEE dates[], unsigned int actual_seals[], int size, unsigned int seed_value) {
	
	for (int i = 0; i<size; i++){
		get_date(&dates[i]);
	}
	texts[0] = "This is a sealed diary.";
	texts[1] = "This diary is for the purpose of the FOCP assignment.";
	texts[2] = "Each diary entry is saved with the date and time it was created.";
	texts[3] = "Use the menu to write or view diary entries.";
	texts[4] = "The diary keeps your notes organized in one place.";
	texts[5] = "You can add a personal note whenever you need to remember something.";
	texts[6] = "Choose the display option to read saved entries.";
	texts[7] = "Every entry has its own date and time.";
	texts[8] = "Keep your thoughts safe in this digital diary.";
	texts[9] = "Thank you for using the diary program.";

	seal(texts, dates, actual_seals, size, seed_value);

	return 0;
}
int tamper_entry(string texts[], DATEE dates[], int size) {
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
	filled_entries_size = size - empty_entries;

	for (int i = 0; i < size; i++) {
		if (texts[i].empty()) {
			empty_entries++;
		}
	}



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

	if (entry_to_add < 1 || entry_to_add > size) {
		cout << "Invalid entry number. Exiting to main menu." << endl;
		system("pause");
		return 0;
	}

	cout << R"(-----------------------------------------------------------------------------)" << endl;

	get_date(&dates[entry_to_add - 1]);

	cout << "Please enter the text for entry " << entry_to_add << ": ";
	cin.ignore(); // To ignore the newline character left in the buffer
	getline(cin, texts[entry_to_add - 1]);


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

int write_diary(string texts[], DATEE dates[], unsigned int actual_seals[], int size, unsigned int seed_value) {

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

	if (filled_entries_size > 0) {
		cout << "The following entries are already filled:" << endl;
		for (int i = 0; i < size; i++) {
			if (!(texts[i] == "")) {
				cout << "\nEntry " << i + 1 << ": " << texts[i] << endl;
			}
		}
	}


	for (int i = 0; i < size; i++) {
		if (texts[i].empty()) {
			empty_entries++;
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

	cout << R"(-----------------------------------------------------------------------------)" << endl;

	get_date(&dates[entry_to_add - 1]);

	cout << "Please enter the text for entry " << entry_to_add << ": ";
	cin.ignore(); // To ignore the newline character left in the buffer
	getline(cin, texts[entry_to_add - 1]);

	

	seal(texts, dates, actual_seals, size, seed_value);

	cout << endl;
	cout << "Entry " << entry_to_add << " has been added/modified successfully." << endl;

	system("pause");

	return 0;
}

int verify_diary(string texts[], DATEE dates[], unsigned int seals[], unsigned int actual_seals[], int size, unsigned int seed_value) {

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

	seal(texts, dates, seals, size, seed_value);

	for (int i = 0; i < size; i++) {
		if (seals[i] != actual_seals[i]) {
			cout << "Entry " << i + 1 << " has been tampered with!" << endl;
		}
		else {
			cout << "Entry " << i + 1 << " is intact." << endl;
		}
	}

	cout << "\nVerification complete." << endl;

	cout << "Would you like to view the seals? (y/n): ";
	char choice;
	cin >> choice;

	if (choice == 'y' || choice == 'Y') {
		cout << "\nSeals:" << endl;
		for (int i = 0; i < size; i++) {
			cout << "Entry " << i + 1 << ": " << seals[i] << endl;
		}
	}

	system("pause");
	return 0;
}

int display_entries(string texts[], DATEE dates[], int size) {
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
	cout << "Would you like to change the seed value? (y/n): ";
	char choice;
	cin >> choice;

	if (choice == 'y' || choice == 'Y') {
		cout << "Enter the new seed value: ";
		cin >> *seed_value;

		seal(texts, dates, actual_seals, size, *seed_value);

		cout << "The seed value has been updated to: " << *seed_value << endl;

		system("pause");
	}

	return *seed_value;
}

int seal(string texts[], DATEE dates[],unsigned int seals[], int size, unsigned int seed_value) {


	int string_length = 0;

	for (int i = 0; i < size; i++) {
		string_length = texts[i].length();
		seals[i] = 0; // Initialize the seal to 0
		for (int j = 0; j < string_length; j++) {
			seals[i] += (((texts[i][j])*(j + 1)) + seed_value);
		}
		for (int i = 0; i < size; i++) {
			seals[i] += (dates[i].seconds + dates[i].minutes + dates[i].hours + dates[i].day + dates[i].month + dates[i].year); // Add the date values to the seal
		}
	}
	for (int i = 1; i < size; i++) {
		seals[i] += seals[i - 1]; // cumulative sum of previous seals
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

	cout << "-------------------------------------------------------------------" << endl;

	cout << "Enter your choice: ";

	int choice;

	cin >> choice;

	//function to display the main menu
	return choice;
}




int main() {

	fullscreen();

	const int MAX = 10; // Maximum number of entries in the diary
	unsigned int seed_value = 6378 + 1944 + 4654;

	DATEE dates[MAX];
	string texts[MAX];// Array to store the diary entries
	unsigned int seals[MAX];// Array to store the seals for each entry
	unsigned int actual_seals[MAX];// Array to store the previous seals for each entry
	int count = 0;
	int main_menu_choice = 0;

	fill_entries(texts, dates, actual_seals, MAX, seed_value);

	while (main_menu_choice != 6) {
		system("cls");
		welcome();


		main_menu_choice = main_menu();
		switch (main_menu_choice) {
		case 1:
			write_diary(texts, dates, actual_seals, MAX, seed_value);
			break;
		case 2:
			display_entries(texts, dates, MAX);
			break;
		case 3:
			verify_diary(texts, dates, seals, actual_seals, MAX, seed_value);
			break;
		case 4:
			tamper_entry(texts, dates, MAX);
			break;
		case 5:
			seed(texts, dates, actual_seals, MAX, &seed_value);
			break;
		case 6:
			cout << "Exiting the program. Goodbye!" << endl;
			break;
		default:
			cout << "Invalid choice. Please try again." << endl;
		}
	}


}
