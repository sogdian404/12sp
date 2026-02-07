#include <windows.h>
#include <iostream>
#include <thread>
#include <conio.h>
HANDLE hMutex = OpenMutex(SYNCHRONIZE, FALSE, TEXT("mutexCommon"));
HANDLE hMutexHost = OpenMutex(SYNCHRONIZE, FALSE, TEXT("mutexHost"));

int main() {
	std::cout << "Client started. Press 'r' to send request...\n1 - low priority\n2 - normal priority\n3 - high priority\n"<<std::endl;
	while (true)
	{
		char key = _getch();
		switch (key)
		{
		case 'r': {
			DWORD result = WaitForSingleObject(hMutexHost, 0);
			if (result == WAIT_OBJECT_0) {
				ReleaseMutex(hMutexHost);
				WaitForSingleObject(hMutex, INFINITE);
				std::cout << "sending request";
				Sleep(1000);
				std::cout << ".";
				Sleep(1000);
				std::cout << ".";
				Sleep(1000);
				std::cout << ".";
				Sleep(1000);
				std::cout << ".";
				Sleep(1000);
				std::cout << ".";

				WaitForSingleObject(hMutexHost, INFINITE);
				ReleaseMutex(hMutex);
				system("cls");
				std::cout << "Press 'r' to send request...\n";
				ReleaseMutex(hMutexHost);
			}
			else if (result == WAIT_TIMEOUT) {
				std::cout << "Printer is busy. Please wait...\n";
				WaitForSingleObject(hMutexHost, INFINITE);
				ReleaseMutex(hMutexHost);
				WaitForSingleObject(hMutex, INFINITE);
				std::cout << "sending request";
				Sleep(1000); std::cout << "."; Sleep(1000); std::cout << "."; Sleep(1000); std::cout << "."; Sleep(1000); std::cout << ".";
				Sleep(1000);
				std::cout << ".";
				WaitForSingleObject(hMutexHost, INFINITE);
				ReleaseMutex(hMutex);
				system("cls");
				std::cout << "Press 'r' to send request...\n";
				ReleaseMutex(hMutexHost);
			}

			break;
		}
		case '1': {
			// low priority
			SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_LOWEST);
			std::cout << "Low priority set.\n";
			break;
		}
		case '2': {
			// normal priority
			SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_NORMAL);
			std::cout << "Normal priority set.\n";
			break;
		}
		case '3': {
			// high priority
			SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST);
			std::cout << "High priority set.\n";
			break;
		}
		}
	}
	CloseHandle(hMutex);
	CloseHandle(hMutexHost);
}