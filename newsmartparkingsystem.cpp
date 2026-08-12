#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <ctime>
using namespace std;
#define max_cars 2000
#define max_hours 3000
#define max_waiting 100
struct car {
    string name;
    string plate;
    string ownername;
    time_t entertime;
    time_t exittime;
    bool inside;
};

struct problem {
    string name;
    string plate;
    string ownername;
    string description;
};

struct lostcar {
    string name;
    string plate;
    string ownername;
    time_t entertime;
};

struct waitingcar {
    string name;
    string plate;
    string ownername;
    time_t requesttime;
};

struct guard {
    string name;
    int id;
};
vector<car> cars;
vector<problem> problems;
vector<lostcar> lostcars;
vector<guard> guards;
waitingcar waiting[max_waiting];
int front = -1;
int rear = -1;

int carcount = 0;
int problemcount = 0;
int lostcarcount = 0;
int guardcount = 0;
int waitingcount = 0;
void addwaitingcar(waitingcar newcar) {
    if (waitingcount == max_waiting) {
        cout << "waiting queue is full" << endl;
        return;
    }

    if (front == -1) {
        front = 0;
    }

    rear = (rear + 1) % max_waiting;
    waiting[rear] = newcar;
    ofstream file("waiting.txt", ios::app);

	file << newcar.name << endl;
	file << newcar.plate << endl;
	file << newcar.ownername << endl;
	file << newcar.requesttime << endl;
	file.close();
    waitingcount++;
}
void updatewaitingfile() {

    ofstream file("waiting.txt");

    for (int i = 0; i < waitingcount; i++) {

        int index = (front + i) % max_waiting;

        file << waiting[index].name << endl;
        file << waiting[index].plate << endl;
        file << waiting[index].ownername << endl;
        file << waiting[index].requesttime << endl;
    }

    file.close();
}
void removewaitingcar() {
    if (waitingcount == 0) {
        cout << "waiting queue is empty" << endl;
        return;
    }

    front = (front + 1) % max_waiting;
    waitingcount--;

    if (waitingcount == 0) {
        front = -1;
        rear = -1;
    }

    updatewaitingfile();
}
void addcar(car newcar) {
    if (carcount == max_cars) {
        cout << "parking is full" << endl;
        return;
    }

    cars.push_back(newcar);
    carcount++;
    ofstream file("cars.txt", ios::app);

	file << newcar.name << endl;
	file << newcar.plate << endl;
	file << newcar.ownername << endl;
	file << newcar.entertime << endl;
	file.close();
}
void movefromwaiting() {

    if (waitingcount == 0) {
        cout << "waiting queue is empty" << endl;
        return;
    }

    if (carcount == max_cars) {
        cout << "parking is full" << endl;
        return;
    }


    cout << "first waiting car:" << endl;
    cout << "name: " << waiting[front].name << endl;
    cout << "plate: " << waiting[front].plate << endl;
    cout << "owner: " << waiting[front].ownername << endl;


    char answer;

    cout << "did car enter parking? (y/n): ";
    cin >> answer;


    if (answer == 'y' || answer == 'Y') {

        car newcar;

        newcar.name = waiting[front].name;
        newcar.plate = waiting[front].plate;
        newcar.ownername = waiting[front].ownername;

        newcar.entertime = time(0);
        newcar.inside = true;


        addcar(newcar);

        removewaitingcar();

        cout << "car moved to parking" << endl;
    }
    else {
        cout << "car stays in waiting list" << endl;
    }
}

void updatecarsfile() {

    ofstream file("cars.txt");

    for (int i = 0; i < carcount; i++) {

        file << cars[i].name << endl;
        file << cars[i].plate << endl;
        file << cars[i].ownername << endl;
        file << cars[i].entertime << endl;
    }

    file.close();
}
void exitcar(string plate) {

    for (int i = 0; i < carcount; i++) {

        if (cars[i].plate == plate) {

            time_t now = time(0);

            double hours = difftime(now, cars[i].entertime) / 3600;

            int cost = hours * 10000;

            cout << "parking time: " << hours << " hours" << endl;
            cout << "payment: " << cost << endl;

            char pay;
            cout << "payment done? (y/n): ";
            cin >> pay;

            if (pay == 'y' || pay == 'Y') {

                cars.erase(cars.begin() + i);
                carcount--;
				updatecarsfile();
                cout << "car delivered" << endl;
            }
            else {
                cout << "car cannot be delivered" << endl;
            }

            return;
        }
    }

    cout << "car not found" << endl;
}
void addproblem(problem newproblem) {
    problems.push_back(newproblem);

    ofstream file("problems.txt", ios::app);

    file << newproblem.name << endl;
    file << newproblem.plate << endl;
    file << newproblem.ownername << endl;
    file << newproblem.description << endl;

    file.close();

    problemcount++;
}
void addlostcar(lostcar newlostcar) {
    lostcars.push_back(newlostcar);

    ofstream file("lostcars.txt", ios::app);

    file << newlostcar.name << endl;
    file << newlostcar.plate << endl;
    file << newlostcar.ownername << endl;

    file.close();

    lostcarcount++;
}
void checklostcars() {
    time_t now = time(0);

    for (int i = 0; i < carcount; i++) {
        double hours = difftime(now, cars[i].entertime) / 3600;

        if (hours > max_hours) {
            lostcar newlostcar;

            newlostcar.name = cars[i].name;
            newlostcar.plate = cars[i].plate;
            newlostcar.ownername = cars[i].ownername;
            newlostcar.entertime = cars[i].entertime;

            addlostcar(newlostcar);

            cars.erase(cars.begin() + i);
            carcount--;
            updatecarsfile();
            i--;
        }
    }
}
void searchcar(string plate) {
    for (int i = 0; i < carcount; i++) {
        if (cars[i].plate == plate) {
            cout << "car found" << endl;
            cout << "name: " << cars[i].name << endl;
            cout << "owner: " << cars[i].ownername << endl;
            return;
        }
    }

    for (int i = 0; i < lostcarcount; i++) {
        if (lostcars[i].plate == plate) {
            cout << "car is in lost cars" << endl;
            cout << "name: " << lostcars[i].name << endl;
            cout << "owner: " << lostcars[i].ownername << endl;
            return;
        }
    }

    cout << "car not found" << endl;
}
void searchproblem(string plate) {
    for (int i = 0; i < problemcount; i++) {
        if (problems[i].plate == plate) {
            cout << "special condition found" << endl;
            cout << "owner: " << problems[i].ownername << endl;
            cout << "description: " << problems[i].description << endl;
            return;
        }
    }

    cout << "condition not found" << endl;
}
void showcount() {
    cout << "inside cars: " << carcount << endl;
    cout << "waiting cars: " << waitingcount << endl;
    cout << "lost cars: " << lostcarcount << endl;
    cout << "special conditions: " << problemcount << endl;
    cout << "guards: " << guardcount << endl;
}
void loadguards() {
    ifstream file("guards.txt");

    guard newguard;

    while (file >> newguard.name >> newguard.id) {
        guards.push_back(newguard);
        guardcount++;
    }

    file.close();
}
bool checkguard(string name, int id) {

    for (int i = 0; i < guardcount; i++) {

        if (guards[i].name == name && guards[i].id == id) {
            return true;
        }
    }

    return false;
}
void loadcars() {

    ifstream file("cars.txt");

    car newcar;

    while (getline(file, newcar.name)) {

        getline(file, newcar.plate);

        getline(file, newcar.ownername);

        file >> newcar.entertime;

        file.ignore();

        newcar.inside = true;

        cars.push_back(newcar);
        carcount++;
    }

    file.close();
}
void loadlostcars() {

    ifstream file("lostcars.txt");

    lostcar newlostcar;

    while (getline(file, newlostcar.name)) {

        getline(file, newlostcar.plate);

        getline(file, newlostcar.ownername);

        lostcars.push_back(newlostcar);
        lostcarcount++;
    }

    file.close();
}
void loadproblems() {

    ifstream file("problems.txt");

    problem newproblem;

    while (getline(file, newproblem.name)) {

        getline(file, newproblem.plate);

        getline(file, newproblem.ownername);

        getline(file, newproblem.description);

        problems.push_back(newproblem);
        problemcount++;
    }

    file.close();
}
void loadwaitingcars() {

    ifstream file("waiting.txt");

    waitingcar newwaiting;

    while (getline(file, newwaiting.name)) {

        getline(file, newwaiting.plate);

        getline(file, newwaiting.ownername);

        file >> newwaiting.requesttime;

        file.ignore();

        if (waitingcount < max_waiting) {

    if (front == -1)
        front = 0;

    rear = (rear + 1) % max_waiting;

    waiting[rear] = newwaiting;

    waitingcount++;
}
    }

    file.close();
}
int main() {
	loadcars();
	loadlostcars();
	loadwaitingcars();
	loadproblems();
	loadguards();
    string guardname;
    int guardid;

    int attempts = 0;
    bool access = false;

    
do {
        cout << "enter guard name: ";
        cin >> guardname;

        cout << "enter guard id: ";
        cin >> guardid;
        if (checkguard(guardname, guardid)) {
            access = true;
        }
        else {
            attempts++;
            cout << "wrong information" << endl;
        }

    } while (attempts < 3 && access == false);

    if (access == false) {
        cout << "access denied" << endl;
        return 0;
    }

    cout << "Welcome dear " << guardname << endl;


    int choice;

    do {

        cout << "\n1. add car" << endl;
        cout << "2. remove car" << endl;
        cout << "3. add waiting car" << endl;
        cout << "4. remove waiting car" << endl;
        cout << "5. search car" << endl;
        cout << "6. add problem" << endl;
        cout << "7. search problem" << endl;
        cout << "8. show counts" << endl;
        cout << "9. check lost cars" << endl;
        cout << "0. exit" << endl;

        cout << "choice: ";
        cin >> choice;


        switch(choice) {


        case 1:
        {
            car newcar;

            cout << "enter car name: ";
            cin.ignore();
            getline(cin, newcar.name);

            cout << "enter plate: ";
            cin >> newcar.plate;

            cout << "enter owner name: ";
            cin.ignore();
            getline(cin, newcar.ownername);
            
			newcar.entertime = time(0);
			newcar.inside = true;
			
            addcar(newcar);

            break;
        }


        case 2:
        {
            string plate;

            cout << "enter plate: ";
            cin >> plate;

            exitcar(plate);

            break;
        }


        case 3:
        {
            waitingcar newwaiting;

            cout << "enter car name: ";
            cin.ignore();
            getline(cin, newwaiting.name);

            cout << "enter plate: ";
            cin >> newwaiting.plate;

            cout << "enter owner name: ";
            cin.ignore();
            getline(cin, newwaiting.ownername);
			newwaiting.requesttime = time(0);
            addwaitingcar(newwaiting);

            break;
        }


        case 4:
        {
            removewaitingcar();

            break;
        }


        case 5:
        {
            string plate;

            cout << "enter plate: ";
            cin >> plate;

            searchcar(plate);

            break;
        }


        case 6:
        {
            problem newproblem;

            cout << "enter car name: ";
            cin.ignore();
            getline(cin, newproblem.name);

            cout << "enter plate: ";
            cin >> newproblem.plate;

            cout << "enter owner name: ";
            cin.ignore();
            getline(cin, newproblem.ownername);

            cout << "enter description: ";
            getline(cin, newproblem.description);

            addproblem(newproblem);

            break;
        }


        case 7:
        {
            string plate;

            cout << "enter plate: ";
            cin >> plate;

            searchproblem(plate);

            break;
        }


        case 8:
        {
            showcount();

            break;
        }


        case 9:
        {
            checklostcars();

            break;
        }


        case 0:
        {
            cout << "exit" << endl;

            break;
        }


        default: 
		{
            cout << "wrong choice" << endl;
        }

        }


    }
	 while(choice != 0);


    return 0;
}
