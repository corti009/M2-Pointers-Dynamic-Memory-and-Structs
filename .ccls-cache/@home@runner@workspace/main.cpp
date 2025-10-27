#include <iostream>
#include <limits> 
using namespace std;
int* ReverseArray(const int arr[], int size);
void print(const int arr[], int size);


int main() {
    const int original_data[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    const int SIZE = 10;
    int* reversed_array = nullptr;

    cout << "--- Reverse Array Program ---\n";
  
    cout << "Original array:\n";
  
    print(original_data, SIZE);
  
    cout << "\nReversing array...\n";
  
    reversed_array = ReverseArray(original_data, SIZE);

    cout << "Reversed array:\n";
    
    if (reversed_array != nullptr) {
        print(reversed_array, SIZE);
    } else {
        cerr << "Error: Memory allocation failed.\n";
        return 1; 
    }

    delete[] reversed_array;
    reversed_array = nullptr; 

    cout << "\nDynamic memory cleaned up successfully. Program finished.\n";

    return 0;
}

int* ReverseArray(const int arr[], int size) {
    int* new_reversed_array = new (nothrow) int[size]; 
    if (new_reversed_array == nullptr) {
        return nullptr; 
    }

    for (int i = 0; i < size; ++i) {
        
        new_reversed_array[i] = arr[size - 1 - i];
    }
  
    return new_reversed_array;
}

void print(const int arr[], int size) {
    for (int i = 0; i < size; ++i) {
        cout << arr[i];
        if (i < size - 1) {
            cout << " ";
        }
    }
    cout << endl;
}
