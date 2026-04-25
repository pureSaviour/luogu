//
// Created by Lenovo‘ on 25-12-8.
//

#ifndef CALTIME_H
#define CALTIME_H

#include <chrono>
#include <iostream>
#include <windows.h>
#include <psapi.h>

#define CAL_TIME(x) {\
	auto start = std::chrono::high_resolution_clock::now();\
	x;\
	auto end = std::chrono::high_resolution_clock::now();\
	auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end-start);\
	std::cout << "Workflow takes " << duration.count() << " milliseconds to execute" << std::endl;\
	}

#define CAL_MEMORY(x) {\
	x;\
	HANDLE hProcess = GetCurrentProcess();\
	PROCESS_MEMORY_COUNTERS_EX pmc;\
	if (GetProcessMemoryInfo(hProcess, (PROCESS_MEMORY_COUNTERS*)&pmc, sizeof(pmc))) {\
	std::cout << "Physical Memory Occupy(Workflow):" << pmc.WorkingSetSize / 1024 << " KB" << std::endl;\
	std::cout << "Private Physical Memory Occupy(Workflow):" << pmc.PrivateUsage / 1024 << " KB" << std::endl;\
	std::cout << "Virtual Memory Occupy:" << pmc.PagefileUsage / 1024 << " KB" << std::endl;\
	} else {\
		std::cerr << "Error To Get Handler" << GetLastError() << std::endl;\
	}\
	CloseHandle(hProcess);\
}


#endif //CALTIME_H
