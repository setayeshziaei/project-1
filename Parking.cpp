#include<iostream>
#include<sstream>
#include<string>
#include<fstream>
#include<chrono>
#include<ctime>
#include <iomanip>
#include<cmath>

#define MAXSIZE 20
#define LOG_FILE "LOG.txt"
#define CONFIG_FILE "CONFIG.txt"
#define CAPACITY_FILE "CAPACITY.txt"

struct Config {
	std::string Time;
	std::string cost;
};

struct Car {
	std::string Plak;
	std::string Timein;
	std::string Timeout;
	std::string cost;
	int taradod = 1;
};

void menu();
std::string getCurrentTime();
void registerEntry();
void registerExit();
void showParkingStatus();
void displayReports();
void Dailyfinancialreport();
void Weeklyfinancialreport();
void Monthlyfinancialreport();
void Cartrafficreport();
void settingsMenu();
bool isCarInParking(std::string plak);
bool wasCarInParking(std::string plak);
bool isValidLicensePlate(std::string plak);
bool carinArrey();
int calculateCost(std::string timeIn, std::string timeOut);
int calculateTimeDifference(std::string timeIn, std::string timeOut);
int getCurrentCar();
void parseTime(const std::string& timeStr, int& year, int& month, int& day, int& hour, int& minute, int& second);
std::string findEntryTime(std::string plak);
void updateExitRecord(std::string plak, std::string exitTime, int cost);
void listAllCars();
void searchcar();

int main() {
	std::cout << "Parking Management System " << std::endl;
	std::cout << "Welcome!" << std::endl;
	menu();
	return 0;
}

void menu() {
	int choice;

	while (true) {
		std::cout << "\nMain Menu " << std::endl;
		std::cout << "1. Register Car Entry" << std::endl;
		std::cout << "2. Register Car Exit" << std::endl;
		std::cout << "3. Show Parking Status" << std::endl;
		std::cout << "4. List All Cars" << std::endl;
		std::cout << "5. Reports" << std::endl;
		std::cout << "6. Settings" << std::endl;
		std::cout << "7. Search Car" << std::endl;
		std::cout << "8. Exit Program" << std::endl;
		std::cout << "Please choose an option: ";
		std::cin >> choice;

		system("cls");

		switch (choice) {
		case 1:
			registerEntry();
			break;
		case 2:
			registerExit();
			break;
		case 3:
			showParkingStatus();
			break;
		case 4:
			listAllCars();
			break;
		case 5:
			displayReports();
			break;
		case 6:
			settingsMenu();
			break;
		case 7:
			searchcar();
			break;
		case 8:
			std::cout << "Thank you for using our system. Goodbye!" << std::endl;
			exit(0);
		default:
			std::cout << "Invalid option! Please enter a number between 1-7." << std::endl;
		}
	}
}

std::string getCurrentTime() {
	auto now = std::chrono::system_clock::now();
	time_t now_c = std::chrono::system_clock::to_time_t(now);
	tm localTime;

	if (localtime_s(&localTime, &now_c) != 0) {
		return "Error: Time conversion failed";
	}

	std::stringstream ss;
	ss << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S");
	return ss.str();
}

bool isValidLicensePlate(std::string plak) {
	if (plak.size() != 6)
		return false;

	if (!isdigit(plak[0]) || !isdigit(plak[1]))
		return false;

	if (!isalpha(plak[2]))
		return false;

	for (int i = 3; i < 6; i++)
		if (!isdigit(plak[i]))
			return false;

	return true;
}

bool isCarInParking(std::string plak) {
	std::ifstream f(LOG_FILE, std::ios::in);
	if (!f) {
		return false;
	}

	Car car;
	int count = 0;

	while (count < MAXSIZE && getline(f >> std::ws, car.Plak, ';')) {
		getline(f >> std::ws, car.Timein, ';');
		getline(f >> std::ws, car.Timeout, ';');
		getline(f >> std::ws, car.cost, '\n');

		if (car.Plak == plak && car.Timeout == "-") {
			f.close();
			return true;
		}
		count++;
	}

	f.close();
	return false;
}

int getCurrentCar()
{

	std::ifstream f(LOG_FILE, std::ios::in);
	if (!f) {
		std::cout << "Error opening LOG file!" << std::endl;
		return 0;
	}

	Car car;
	int carsInParking = 0;

	while (getline(f >> std::ws, car.Plak, ';')) {
		getline(f >> std::ws, car.Timein, ';');
		getline(f >> std::ws, car.Timeout, ';');
		getline(f >> std::ws, car.cost, '\n');

		if (car.Timeout == "-") {
			carsInParking++;
		}

	}

	f.close();
	return carsInParking;

}

int Capacity() {
	std::ifstream f(CAPACITY_FILE, std::ios::in);
	if (!f) {
		std::cout << "Error opening capacity file!" << std::endl;
		return 0;
	}

	std::string line;
	getline(f, line);
	std::stringstream ss(line);
	std::string key, value;
	getline(ss, key, ':');
	getline(ss, value);
	return std::stoi(value);

}

void registerEntry() {
	std::cout << "Car Entry Registration " << std::endl;

	int capacity = Capacity();
	int currentCars = getCurrentCar();
	if (currentCars >= capacity) {
		std::cout << "Warning capacity is full! \n";
	}

	Car newCar;

	while (true) {
		std::cout << "Enter license plate (format: 12A345): ";
		std::cin >> newCar.Plak;

		if (!isValidLicensePlate(newCar.Plak)) {
			std::cout << "Invalid license plate! Correct format: 2 digits, 1 letters, 3 digits" << std::endl;
			continue;
		}

		if (isCarInParking(newCar.Plak)) {
			std::cout << "This car is already in the parking lot!" << std::endl;
			return;
		}

		break;
	}

	newCar.Timein = getCurrentTime();
	newCar.Timeout = "-";
	newCar.cost = "0";

	std::cout << "Entry Time: " << newCar.Timein << std::endl;

	std::ofstream f(LOG_FILE, std::ios::app);
	if (!f) {
		std::cout << "Error opening log file!" << std::endl;
		return;
	}

	f << newCar.Plak << ';' << newCar.Timein << ';' << newCar.Timeout << ';' << newCar.cost << std::endl;
	f.close();

	std::cout << "Car entry registered successfully." << std::endl;
}

std::string findEntryTime(std::string plak) {
	std::ifstream f(LOG_FILE, std::ios::in);
	if (!f) {
		return "";
	}

	Car car;
	std::string entryTime = "";

	while (getline(f >> std::ws, car.Plak, ';')) {
		getline(f >> std::ws, car.Timein, ';');
		getline(f >> std::ws, car.Timeout, ';');
		getline(f >> std::ws, car.cost, '\n');

		if (car.Plak == plak && car.Timeout == "-") {
			entryTime = car.Timein;
			break;
		}
	}

	f.close();
	return entryTime;
}

void parseTime(const std::string& timeStr, int& year, int& month, int& day,
	int& hour, int& minute, int& second) {
	std::stringstream ss(timeStr);
	char dash1, dash2, space, colon1, colon2;
	ss >> year >> dash1 >> month >> dash2 >> day >> space
		>> hour >> colon1 >> minute >> colon2 >> second;
}

int calculateTimeDifference(std::string timeIn, std::string timeOut) {
	int year1, month1, day1, hour1, minute1, second1;
	int year2, month2, day2, hour2, minute2, second2;

	parseTime(timeIn, year1, month1, day1, hour1, minute1, second1);
	parseTime(timeOut, year2, month2, day2, hour2, minute2, second2);

	int totalMinutes1 = (month1 * 30 + day1) * 24 * 60 + hour1 * 60 + minute1;
	int totalMinutes2 = (month2 * 30 + day2) * 24 * 60 + hour2 * 60 + minute2;

	return totalMinutes2 - totalMinutes1;
}

int calculateCost(std::string timeIn, std::string timeOut) {
	int parkingMinutes = calculateTimeDifference(timeIn, timeOut);

	int price30min = 50000;
	int price1h = 80000;
	int price24h = 900000;

	std::ifstream configFile(CONFIG_FILE, std::ios::in);
	if (configFile) {
		std::string line;
		while (getline(configFile, line)) {
			std::stringstream ss(line);
			std::string key, value;
			getline(ss, key, ':');
			getline(ss, value);

			if (key == "30min") price30min = std::stoi(value);
			else if (key == "1Ph") price1h = std::stoi(value);
			else if (key == "24Ph") price24h = std::stoi(value);
		}
		configFile.close();
	}
	else {
		std::cout << "Config file not found\n";
	}

	if (parkingMinutes <= 30) {
		return price30min;
	}
	else if (parkingMinutes <= 24 * 60) {
		int hours = (parkingMinutes + 59) / 60;
		return hours * price1h;
	}
	else {
		int fullDays = parkingMinutes / (24 * 60);
		int remainingMinutes = parkingMinutes % (24 * 60);
		int remainingHours = (remainingMinutes + 59) / 60;
		return fullDays * price24h + remainingHours * price1h;
	}
}

void updateExitRecord(std::string plak, std::string exitTime, int cost) {
	std::ifstream inFile(LOG_FILE, std::ios::in);
	if (!inFile) {
		std::cout << "Error opening file for reading!" << std::endl;
		return;
	}

	Car cars[MAXSIZE];
	int count = 0;

	while (count < MAXSIZE && getline(inFile >> std::ws, cars[count].Plak, ';')) {
		getline(inFile >> std::ws, cars[count].Timein, ';');
		getline(inFile >> std::ws, cars[count].Timeout, ';');
		getline(inFile >> std::ws, cars[count].cost, '\n');
		count++;
	}
	inFile.close();

	bool found = false;
	for (int i = 0; i < count; i++) {
		if (cars[i].Plak == plak && cars[i].Timeout == "-") {
			cars[i].Timeout = exitTime;
			cars[i].cost = std::to_string(cost);
			found = true;
			break;
		}
	}

	if (!found) {
		std::cout << "Error: Car record not found!" << std::endl;
		return;
	}

	std::ofstream outFile(LOG_FILE, std::ios::out);
	if (!outFile) {
		std::cout << "Error opening file for writing!" << std::endl;
		return;
	}

	for (int i = 0; i < count; i++) {
		outFile << cars[i].Plak << ';'
			<< cars[i].Timein << ';'
			<< cars[i].Timeout << ';'
			<< cars[i].cost << std::endl;
	}
	outFile.close();
}

void registerExit() {
	std::cout << "Car Exit Registration " << std::endl;

	std::string plak;

	std::cout << "Enter license plate: ";
	std::cin >> plak;

	if (!isCarInParking(plak)) {
		std::cout << "This car is not in the parking lot or has already exited!" << std::endl;
		return;
	}

	std::string entryTime = findEntryTime(plak);
	if (entryTime.empty()) {
		std::cout << "Error finding car entry time!" << std::endl;
		return;
	}

	std::string exitTime = getCurrentTime();
	std::cout << "Entry Time: " << entryTime << std::endl;
	std::cout << "Exit Time: " << exitTime << std::endl;

	int cost = calculateCost(entryTime, exitTime);
	std::cout << "Parking Cost: " << cost << " Rials" << std::endl;

	updateExitRecord(plak, exitTime, cost);

	std::cout << "Car exit registered successfully." << std::endl;
}

void showParkingStatus() {
	std::cout << "Current Parking Status " << std::endl;

	std::ifstream f(LOG_FILE, std::ios::in);
	if (!f) {
		std::cout << "No Log available." << std::endl;
		return;
	}

	Car car;
	int totalCars = 0;
	int carsInParking = 0;

	std::cout << "\nCars currently in parking:" << std::endl;
	std::cout << "---------------------------" << std::endl;

	while (getline(f >> std::ws, car.Plak, ';')) {
		getline(f >> std::ws, car.Timein, ';');
		getline(f >> std::ws, car.Timeout, ';');
		getline(f >> std::ws, car.cost, '\n');

		totalCars++;

		if (car.Timeout == "-") {
			std::cout << "Plate: " << car.Plak << " | Entry: " << car.Timein << std::endl;
			carsInParking++;
		}
	}

	f.close();

	std::cout << "---------------------------" << std::endl;
	std::cout << "Cars in parking: " << carsInParking << std::endl;
	std::cout << "Total records: " << totalCars << std::endl;
}

void listAllCars() {
	std::cout << "All Car Records " << std::endl;

	std::ifstream f(LOG_FILE, std::ios::in);
	if (!f) {
		std::cout << "No log available." << std::endl;
		return;
	}

	Car car;
	int count = 0;

	std::cout << "\nPlate\t\tEntry\t\t\tExit\t\t\tCost" << std::endl;
	std::cout << "------------------------------------------------------------------------" << std::endl;

	while (getline(f >> std::ws, car.Plak, ';')) {
		getline(f >> std::ws, car.Timein, ';');
		getline(f >> std::ws, car.Timeout, ';');
		getline(f >> std::ws, car.cost, '\n');

		std::cout << car.Plak << "\t" << car.Timein << "\t"
			<< car.Timeout << "\t\t" << car.cost << std::endl;
		count++;
	}

	f.close();

	std::cout << "------------------------------------------------------------------------" << std::endl;
	std::cout << "Total records: " << count << std::endl;
}

bool isNumer(const std::string& str) {
	if (str.empty())
		return false;
	for (char c : str) {
		if (!isdigit(c)) return false;
	}
	return true;
}

void Dailyfinancialreport() {
	std::fstream f(LOG_FILE, std::ios::in);
	if (!f) {
		std::cout << "Error opening file for reading!";
		return;
	}
	Car car;
	std::string Year, Mounth, Day;

	std::cout << "Enter InputDate:";
	std::getline(std::cin >> std::ws, Year);
	std::cout << "Enter InputMounth:";
	std::getline(std::cin >> std::ws, Mounth);
	std::cout << "Enter InputDay:";
	std::getline(std::cin >> std::ws, Day);
	int Dailyincome = 0;
	int Totalminutes = 0;
	while (std::getline(f >> std::ws, car.Plak, ';')) {
		std::getline(f >> std::ws, car.Timein, ';');
		std::getline(f >> std::ws, car.Timeout, ';');
		std::getline(f >> std::ws, car.cost, '\n');

		std::stringstream ss(car.Timein);
		std::string timeIn, DateIn;
		ss >> DateIn >> timeIn;
		int year = 0, month = 0, day = 0;
		char dash;
		std::stringstream s(DateIn);

		s >> year >> dash >> month >> dash >> day;
		if (std::to_string(year) == Year &&
			std::to_string(month) == Mounth &&
			std::to_string(day) == Day &&
			std::stoi(car.cost) != 0 && !car.cost.empty() && car.cost != "-") {
			int expence = std::stoi(car.cost);
			Dailyincome += expence;
		}
	}
	f.close();
	std::cout << Dailyincome << " Is Daily income " << std::endl;
	system("pause");
	system("cls");
}

void Weeklyfinancialreport() {
	std::fstream f(LOG_FILE, std::ios::in);
	if (!f) {
		std::cerr << "Error opening file for reading!" << std::endl;
		return;
	}

	Car car;
	int Weeklyincome = 0;
	int Year, Month, Day;

	std::cout << "Enter Year: ";
	std::cin >> Year;
	std::cout << "Enter Month: ";
	std::cin >> Month;
	std::cout << "Enter Day: ";
	std::cin >> Day;

	while (std::getline(f >> std::ws, car.Plak, ';')) {
		std::getline(f >> std::ws, car.Timein, ';');
		std::getline(f >> std::ws, car.Timeout, ';');
		std::getline(f >> std::ws, car.cost, '\n');

		std::stringstream ss(car.Timein);
		std::string DateIn, timeIn;
		ss >> DateIn >> timeIn;

		int year = 0, month = 0, day = 0;
		char dash;
		std::stringstream ss1(DateIn);
		ss1 >> year >> dash >> month >> dash >> day;

		if (!car.cost.empty() && car.cost != "-" && isNumer(car.cost)) {
			if (year == Year && month == Month) {
				if (day <= Day && day >= Day - 6) {
					Weeklyincome += std::stoi(car.cost);
				}
			}
		}
	}

	f.close();
	std::cout << Weeklyincome << " Is Weekly Income " << std::endl;
	system("pause");
	system("cls");
}

bool isdigit(char c) {
	return c >= '0' && c <= '9';
}

void Monthlyfinancialreport() {
	std::fstream f(LOG_FILE);
	if (!f) {
		std::cout << "Error opening file for reading!\n";
		return;
	}

	Car car;
	int MonthlyIncome = 0;
	std::string Year, Month, Day;

	std::cout << "Enter Year: ";
	std::getline(std::cin >> std::ws, Year);
	std::cout << "Enter Month: ";
	std::getline(std::cin >> std::ws, Month);
	std::cout << "Enter Day: ";
	std::getline(std::cin >> std::ws, Day);

	int InputYear = std::stoi(Year);
	int InputMonth = std::stoi(Month);

	while (std::getline(f >> std::ws, car.Plak, ';')) {
		std::getline(f >> std::ws, car.Timein, ';');
		std::getline(f >> std::ws, car.Timeout, ';');
		std::getline(f >> std::ws, car.cost, ';');

		std::stringstream ss(car.Timein);
		std::string Date, time;
		ss >> Date >> time;

		int year = 0, month = 0, day = 0;
		char dash;
		std::stringstream dateStream(Date);
		dateStream >> year >> dash >> month >> dash >> day;

		bool isValidCost = true;
		for (char c : car.cost) {
			if (!isdigit(c)) {
				isValidCost = false;
				break;
			}
		}

		if (isValidCost && !car.cost.empty()) {
			int expense = std::stoi(car.cost);

			bool isSameMonth = (year == InputYear && month == InputMonth);
			bool isPrevMonth = (InputMonth == 1 && year == InputYear - 1 && month == 12) ||
				(year == InputYear && month == InputMonth - 1);

			if (isSameMonth || isPrevMonth) {
				MonthlyIncome += expense;
			}
		}
	}

	f.close();
	std::cout << MonthlyIncome << " is Monthly Income" << std::endl;
	system("pause");
	system("cls");

}

bool carinArrey(Car car[], std::string pelak, int count) {
	for (int i = 0; i <= count; i++)
	{
		if (car[i].Plak == pelak)
			return true;
	}
	return false;
}

void Cartrafficreport() {

	std::string plak;
	std::string timein;
	std::string timeout;
	std::string coste;
	Car car[200];
	Car carcar[100];
	Car cars[100];
	std::ifstream f(LOG_FILE, std::ios::in);
	if (!f) {
		exit(-1);
	}
	int count = 0;
	while (getline(f >> std::ws, plak, ';')) {
		getline(f >> std::ws, timein, ';');
		getline(f >> std::ws, timeout, ';');
		getline(f >> std::ws, coste, '\n');
		if (carinArrey(cars, plak, count) == false)
		{
			cars[count].Plak = plak;
			count++;
		}
		else {
			for (int i = 0; i <= count; i++)
				if (cars[i].Plak == plak)
					cars[i].taradod++;
		}
	}
	f.close();
	for (int i = 0; i < count; i++)
	{
		for (int j = 0; j < count; j++)
		{
			if (cars[i].taradod > cars[j].taradod)
			{
				Car temp = cars[i];
				cars[i] = cars[j];
				cars[j] = temp;
			}
		}
	}
	for (int i = 0; i < 3; i++) {
		std::cout << cars[i].Plak << "\t" << cars[i].taradod++ << "\n";
	}
}

void displayReports() {
	std::cout << "Reporting System " << std::endl;

	int choice;
	std::cout << "1- Daily financial report" << std::endl;
	std::cout << "2- Weekly financial report" << std::endl;
	std::cout << "3- Monthly financial report" << std::endl;
	std::cout << "4- Car traffic report" << std::endl;
	std::cout << "Choice: ";
	std::cin >> choice;
	if (choice == 1)
		Dailyfinancialreport();
	if (choice == 2)
		Weeklyfinancialreport();
	if (choice == 3)
		Monthlyfinancialreport();
	if (choice == 4)
		Cartrafficreport();
}

void settingsMenu() {
	std::cout << "System Settings " << std::endl;

	int choice;
	std::cout << "1.Change pricing" << std::endl;
	std::cout << "2.Change capacity" << std::endl;
	std::cout << "Choice: ";
	std::cin >> choice;

	if (choice == 1) {
		std::string price30min, price1h, price24h;
		std::cout << "Enter pricing details: " << std::endl;

		std::cout << "30 minutes price (Rials): ";
		std::cin >> price30min;

		std::cout << "1 hour price (Rials): ";
		std::cin >> price1h;

		std::cout << "24 hours price (Rials): ";
		std::cin >> price24h;

		std::ofstream configFile(CONFIG_FILE);
		if (!configFile) {
			std::cout << "Can not opening config file!" << std::endl;
			return;
		}

		configFile << "30min:" << price30min << std::endl;
		configFile << "1Ph:" << price1h << std::endl;
		configFile << "24Ph:" << price24h << std::endl;

		configFile.close();
		std::cout << "Pricing saved successfully to configFile" << std::endl;
	}
	if (choice == 2) {
		std::string capacity;
		std::cout << "Enter Capacity: ";
		std::cin >> capacity;

		std::ofstream File(CAPACITY_FILE);
		if (!File) {
			std::cout << "Can not opening capacity file!" << std::endl;
			return;
		}

		File << "capacity:" << capacity << std::endl;
		File.close();
		std::cout << "Capacity saved successfully to File" << std::endl;
	}

}
bool wasCarInParking(std::string plak) {
	std::ifstream f(LOG_FILE, std::ios::in);
	if (!f) {
		return false;
	}

	Car car;
	int count = 0;

	while (count < MAXSIZE && getline(f >> std::ws, car.Plak, ';')) {
		getline(f >> std::ws, car.Timein, ';');
		getline(f >> std::ws, car.Timeout, ';');
		getline(f >> std::ws, car.cost, '\n');

		if (car.Plak == plak && car.Timeout != "-") {
			f.close();
			return true;
		}
		count++;
	}

	f.close();
	return false;
}
void searchcar() {

	std::string plak;
	int capacity = Capacity();
	Car car[200];
	Car minicar[100];
	std::ifstream f(LOG_FILE, std::ios::in);
	if (!f) {
		exit(-1);
	}
	int count = 0;
	while (getline(f >> std::ws, car[count].Plak, ';')) {
		getline(f >> std::ws, car[count].Timein, ';');
		getline(f >> std::ws, car[count].Timeout, ';');
		getline(f >> std::ws, car[count].cost, '\n');
		count++;
	}
	f.close();
	int k = 0;
	std::cout << "Enter license plate (format: 12A345): ";
	std::cin >> plak;
	for (int i = 0; i <= count; i++)
	{
		if (car[i].Plak == plak)
		{
			minicar[k] = car[i];
			k++;

		}
	}
	if (k == 0) {
		std::cout << "car not in parking" << std::endl;
	}
	else {
		std::cout << minicar[0].Plak << "\n";
		for (int i = 0; i < k; i++)
		{
			std::cout << "Entry Time::" << minicar[i].Timein << '\n' << "Exit Time:" << minicar[i].Timeout << "\n" << "Cost:" << minicar[i].cost << std::endl;
		}
	}
}


