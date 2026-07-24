#include <iostream>
#include <windows.h>

using namespace std;

int main()
{

    // 1. Information about the target process


    DWORD processID = 28004;

    // Address of the variable inside the target process
    uintptr_t healthAddress = 0x6a454ffc88;


    // 2. Open the target process


    HANDLE hProcess = OpenProcess(
        PROCESS_ALL_ACCESS,   // Full access
        FALSE,                // Do not inherit the handle
        processID             // PID of the target process
    );

    if (hProcess == NULL)
    {
        cout << "Failed to open process." << endl;
        cout << "Error: " << GetLastError() << endl;
        return 1;
    }

    cout << "Successfully opened the process!" << endl;

    // 3. Read the health value


    int currentHealth = 0;      // Where Windows will store the value
    SIZE_T bytesRead = 0;        // Number of bytes actually read

    BOOL readSuccess = ReadProcessMemory(
        hProcess,                        // Process handle
        (LPCVOID)healthAddress,          // Address inside target process
        &currentHealth,                  // Store the value here
        sizeof(currentHealth),           // Read 4 bytes
        &bytesRead                       // Store number of bytes read
    );

    if (!readSuccess)
    {
        cout << "ReadProcessMemory failed." << endl;
        cout << "Error: " << GetLastError() << endl;

        CloseHandle(hProcess);
        return 1;
    }

    cout << "\n===== READ RESULT =====" << endl;
    cout << "Health: " << currentHealth << endl;
    cout << "Bytes Read: " << bytesRead << endl;

 
    // 4. Change the health
  

    int newHealth = 1337;

    BOOL writeSuccess = WriteProcessMemory(
        hProcess,                    // Process handle
        (LPVOID)healthAddress,       // Address to overwrite
        &newHealth,                  // New value
        sizeof(newHealth),           // Write 4 bytes
        NULL                         // Don't care how many bytes were written
    );

    if (!writeSuccess)
    {
        cout << "WriteProcessMemory failed." << endl;
        cout << "Error: " << GetLastError() << endl;

        CloseHandle(hProcess);
        return 1;
    }

    cout << "\nHealth successfully changed to " << newHealth << endl;

    //==================================================
    // 5. Cleanup
    //==================================================

    CloseHandle(hProcess);

    cout << "\nHandle closed." << endl;

    return 0;
}