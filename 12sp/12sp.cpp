#include <iostream>
#include <Windows.h>
#include <conio.h>

using namespace std;
    const TCHAR* mutexName = TEXT("mutexCommon");
    HANDLE hMutex;
    const TCHAR* mutexNameHost = TEXT("mutexHost");
    HANDLE hMutexHost;

    wchar_t lpszFirst[] = L"\"D:\\UCHEBNIE\\isomatov_h\\ИХС trpo-sp\\SP\\12sp\\x64\\Debug\\Client.exe\"";
    void Print()
    {
        
    }
    void NewClient()
    {
        STARTUPINFO siFirst;
        PROCESS_INFORMATION piFirst;
        ZeroMemory(&siFirst, sizeof(STARTUPINFO));
        siFirst.cb = sizeof(STARTUPINFO);
        
        if (CreateProcess(NULL, lpszFirst, NULL, NULL, FALSE, CREATE_NEW_CONSOLE, NULL, NULL, &siFirst, &piFirst))
        {
            cout << "Process Client is created!\n";
        }
        else
        cout << "Process Client is not created!\n";
        GetLastError();
    }
    DWORD WINAPI GuestCreator(LPVOID param)
    {
            while (true)
        {
            
            switch (_getch())
            {
            case '1':
            {
                NewClient();
                break;
            }
            }
            
        }
    }
    int main()
    {
        hMutex = CreateMutex(NULL, FALSE, mutexName);
        hMutexHost = CreateMutex(NULL, FALSE, mutexNameHost);
        DWORD idThread;
        HANDLE hthread = CreateThread(NULL,   0,     (LPTHREAD_START_ROUTINE)GuestCreator,   NULL,  0, &idThread);

        cout << "Printer is ready!\n\n";
        
        cout << "1 - New client\n";
        while (true)
        {
            DWORD result = WaitForSingleObject(hMutex, 0);
            if (result == WAIT_OBJECT_0) {
                ReleaseMutex(hMutex);
            }
            else if (result == WAIT_TIMEOUT) {
                WaitForSingleObject(hMutexHost, 0);
                int timer = 0;
                int waitTime = rand() % 15000 + 5000;
                while (timer < waitTime)
                {
                    if (timer >= 10000) {
                        cout << "!!! P R I N T I N G   E R R O R !!!";
                    }
                    else {
                        cout << "P R I N T I N G";
                    }
                    Sleep(100);
                    timer += 100;
                    system("cls");
                }
                cout << "Printer is ready!\n\n";
                cout << "1 - New client\n";
                Sleep(10);
                ReleaseMutex(hMutexHost);
            }
            Sleep(10);
        }

       
    }

