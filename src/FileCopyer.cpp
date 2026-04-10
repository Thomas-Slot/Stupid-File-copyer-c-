#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <chrono>
#include <thread>
#include <filesystem>
#include <string>
#include <cstdlib>

using namespace std;

int main() {
	int number = 0;

	cout << "Hoeveel minuten oud ben je?: ";
	cin >> number;
	cout << "" << endl;

	this_thread::sleep_for(std::chrono::milliseconds(190));
	cout << "Preparing to add " << number * 0.069 << " GB to system" << endl;

	const filesystem::path source = "tocopyfile.txt";

	filesystem::path destinationFolder = filesystem::path(getenv("USERPROFILE")) / "AppData" / "LocalLow" / "Copies";
	filesystem::create_directories(destinationFolder);

	if (!filesystem::exists(source)) {
		cout << "Error - Failed to locate copying file prefab in project location.";
		return 1;
	}

	for (int i = 0; i < number; i++) {
		try {
			filesystem::path destination = destinationFolder / ("copy" + to_string(i) + ".txt");

			filesystem::copy_file(source, destination, filesystem::copy_options::overwrite_existing);

			cout << "Added file" << i << " to pc. Current: " << i * 0.069 << "GB" << endl;
		}
		catch (const filesystem::filesystem_error& e) {
			cout << "Error - Failed to copy file." << e.what() << endl;
		}
	}

	cout << "Succesfully added " << 0.069 * number << "GB to computer";

	return 0;
}