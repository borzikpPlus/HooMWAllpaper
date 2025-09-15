#include <iostream>
#include <cstring>
using namespace std;

class Room {
private:
    char* room_name;
    int area;
    bool ceiling_glue;
public:
    Room() {
        room_name = nullptr;
        area = 0;
        ceiling_glue = false;
    }

    ~Room() {
        delete[] room_name;
    }

    void Initialize(const char* name, int sq_meters, bool glue) {
        room_name = new char[strlen(name) + 1];
        strcpy_s(room_name, strlen(name) + 1, name);

        area = sq_meters;
        ceiling_glue = glue;
    }

    int Area() {
        return area;
    }
};

class Apartment {
private:
    Room* list_of_rooms;
    int count;
public:
    Apartment() {
        list_of_rooms = nullptr;
        count = 0;
    }

    void LoadRooms(Room* rooms, int n) {
        list_of_rooms = rooms;
        count = n;
    }

    int CalculateTotalArea() {
        int total = 0;
        for (int i = 0; i < count; i++) {
            total += list_of_rooms[i].Area();
        }
        return total;
    }
};

class Wallpaper {
private:
    char* type;
    int length;
    int width;
    int cost;
public:
    Wallpaper() {
        type = nullptr;
        length = 0;
        width = 0;
        cost = 0;
    }

    Wallpaper(const char* n, int l, int w, int c) {
        type = new char[strlen(n) + 1];
        strcpy_s(type, strlen(n) + 1, n);

        length = l;
        width = w;
        cost = c;
    }

    ~Wallpaper() {
        delete[] type;
    }

    int RollArea() {
        return length * width;
    }

    int NeededRolls(int surface) {
        int oneRoll = RollArea();
        return (surface + oneRoll - 1) / oneRoll;
    }

    int FinalCost(int surface) {
        return NeededRolls(surface) * cost;
    }
};

int main() {
    cout << "How many rooms does the apartment have? ";
    int n;
    cin >> n;

    Room* arr = new Room[n];
    Apartment flat;

    for (int i = 0; i < n; i++) {
        char rname[100];
        int sq;
        bool glue;

        cout << "Room name: ";
        cin >> rname;
        cout << "Area (m^2): ";
        cin >> sq;
        cout << "Glue ceiling? (0/1): ";
        cin >> glue;

        arr[i].Initialize(rname, sq, glue);
    }

    flat.LoadRooms(arr, n);

    char wp_name[100];
    int l, w, c;
    cout << "Wallpaper name: ";
    cin >> wp_name;
    cout << "Length: ";
    cin >> l;
    cout << "Width: ";
    cin >> w;
    cout << "Price: ";
    cin >> c;

    Wallpaper wp(wp_name, l, w, c);
    int total_area = flat.CalculateTotalArea();

    cout << "Total area: " << total_area << endl;
    cout << "Rolls required: " << wp.NeededRolls(total_area) << endl;
    cout << "Total cost: " << wp.FinalCost(total_area) << endl;

    delete[] arr;
    return 0;
}
