#include "DataStructure.h"
#include "ArrayShenanigans/LinkedListToArray.h"
#include "Classes/TDirectory.h"
#include "Classes/TInterface.h"
#include "Classes/TEmployee.h"
#include "Sorts/MergeSort.h"
#include "Sorts/QuickSort.h"

int RunApp(int argc, char* argv[]) {
	// Add to structures
	TDirectory directory;
	directory.Load();
	const int count = directory.GetCount();

	// Sorts linked list using MergeSort (last name, then first name)
	MergeSort(directory.GetList(), count);

	// Sorts array using QuickSort (department, then last name, then first name)
	QuickSort(directory.GetArray(), count, CompareByDepartment);

	// Converts the sorted linked list into a new array
	TEmployee** employeeListAsArray = LinkedListToArray(directory.GetList());

	// Starts up UI
	TInterface ui(&directory, employeeListAsArray);
	ui.Run();

	// Cleanup before exit, the employees are deleted by the directory
	delete[] employeeListAsArray;
	return 0;
}
