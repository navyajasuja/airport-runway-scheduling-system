#include <iostream>
#include <iomanip>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <ctime>
#include <cstdlib>
using namespace std;

const int NUM_RUNWAYS = 3;
const int RUNWAY_TIME = 2;
const int AGE_LIMIT = 3;
int currentStep = 0;

string priorityName(int p){
    if (p == 1)
    return "Normal";
    if (p == 2) 
    return "Delayed";
    if (p == 3) 
    return "Low Fuel";

    return "Emergency";
}

struct Flight{
    string flightNo;
    string type;
    int time;
    int priority;
    string status;
    int addedStep;
    int waitSteps;

    Flight(){
        time = 0;
        priority = 0;
        addedStep = 0;
        waitSteps = 0;
    }
    Flight(string fn, string t, int tm, int p){
        flightNo = fn;
        type = t;
        time = tm;
        priority = p;
        status = "WAITING";
        addedStep = currentStep;
        waitSteps = 0;
    }
};

class HashTable{
    int size;
    vector< vector<Flight> > table;

    int hashFunc(string key){
        int h = 0;
        for(int i = 0; i < key.length(); i++)
            h = (h * 31 + key[i]) % size;
        return h;
    }

public:
    int collisions;

    HashTable(int s){
        size = s;
        table.resize(size);
        collisions = 0;
    }

    void insert(Flight f){
        int idx = hashFunc(f.flightNo);
        if (table[idx].size() > 0)
            collisions++;
        table[idx].push_back(f);
    }

    bool search(string fn, Flight &out){
        int idx = hashFunc(fn);
        for (int i = 0; i < table[idx].size(); i++){
            if (table[idx][i].flightNo == fn){
                out = table[idx][i];
                return true;
            }
        }
        return false;
    }

    int searchSteps(string fn){
        int idx = hashFunc(fn);
        int steps = 0;
        for (int i = 0; i < table[idx].size(); i++){
            steps++;
            if (table[idx][i].flightNo == fn)
                break;
        }
        return steps;
    }

    bool update(string fn, int newPriority){
        int idx = hashFunc(fn);
        for (int i = 0; i < table[idx].size(); i++){
            if (table[idx][i].flightNo == fn){
                table[idx][i].priority = newPriority;
                return true;
            }
        }
        return false;
    }

    bool remove(string fn){
        int idx = hashFunc(fn);
        for(int i = 0; i < table[idx].size(); i++){
            if(table[idx][i].flightNo == fn){
                table[idx].erase(table[idx].begin() + i);
                return true;
            }
        }
        return false;
    }

    int longestChain(){
        int longest = 0;
        for(int i = 0; i < size; i++){
            if(table[i].size() > longest)
                longest = table[i].size();
        }
        return longest;
    }
};

class ProbingTable{
    int size;
    vector<Flight> slots;
    vector<int> used;

    int hashFunc(string key){
        int h = 0;
        for(int i = 0; i < key.length(); i++)
            h = (h * 31 + key[i]) % size;
        return h;
    }

public:
    int collisions;
    int extraProbes;

    ProbingTable(int s){
        size = s;
        slots.resize(size);
        used.assign(size, 0);
        collisions = 0;
        extraProbes = 0;
    }

    bool insert(Flight f){
        int idx = hashFunc(f.flightNo);
        int count = 0;
        if (used[idx] == 1)
            collisions++;
        while (used[idx] == 1){
            idx = (idx + 1) % size;
            extraProbes++;
            count++;
            if (count >= size)
                return false;
        }
        slots[idx] = f;
        used[idx] = 1;
        return true;
    }

    int searchSteps(string fn){
        int idx = hashFunc(fn);
        int steps = 1;
        while (used[idx] == 1 && slots[idx].flightNo != fn){
            idx = (idx + 1) % size;
            steps++;
            if (steps > size)
                break;
        }
        return steps;
    }
};

class MaxHeap{
    vector<Flight> heap;

    int parent(int i){ 
        return i / 2; 
    }
    int leftChild(int i){ 
        return 2 * i; 
    }
    int rightChild(int i){ 
        return 2 * i + 1; 
    }

    bool higher(int a, int b){
        if (heap[a].priority != heap[b].priority)
            return heap[a].priority > heap[b].priority;
        return heap[a].time < heap[b].time;
    }

    void heapifyUp(int i){
        while (i > 1 && higher(i, parent(i))){
            swap(heap[i], heap[parent(i)]);
            i = parent(i);
        }
    }

    void heapifyDown(int i){
        int n = heap.size() - 1;
        while (true){
            int l = leftChild(i);
            int r = rightChild(i);
            int big = i;
            if (l <= n && higher(l, big)) big = l;
            if (r <= n && higher(r, big)) big = r;
            if (big == i) break;
            swap(heap[i], heap[big]);
            i = big;
        }
    }

public:
    MaxHeap(){
        heap.push_back(Flight());
    }

    bool empty(){ 
        return heap.size() == 1; 
    }
    int size(){ 
        return heap.size() - 1; 
    }

    void insert(Flight f){
        heap.push_back(f);
        heapifyUp(heap.size() - 1);
    }

    Flight extractTop(){
        Flight t = heap[1];
        heap[1] = heap[heap.size() - 1];
        heap.pop_back();
        if (heap.size() > 1)
            heapifyDown(1);
        return t;
    }

    bool reprioritize(string fn, int newPriority){
        for (int i = 1; i < (int)heap.size(); i++){
            if (heap[i].flightNo == fn){
                int old = heap[i].priority;
                heap[i].priority = newPriority;
                heap[i].waitSteps = 0;
                if (newPriority > old)
                    heapifyUp(i);
                else
                    heapifyDown(i);
                return true;
            }
        }
        return false;
    }

    bool removeFlight(string fn){
        for (int i = 1; i < (int)heap.size(); i++){
            if (heap[i].flightNo == fn){
                int last = heap.size() - 1;
                if (i == last){
                    heap.pop_back();
                } else{
                    heap[i] = heap[last];
                    heap.pop_back();
                    heapifyUp(i);
                    heapifyDown(i);
                }
                return true;
            }
        }
        return false;
    }

    void age(HashTable &ht){
        int n = heap.size() - 1;
        bool changed = false;
        for (int i = 1; i <= n; i++){
            heap[i].waitSteps++;
            if (heap[i].waitSteps >= AGE_LIMIT && heap[i].priority < 3){
                heap[i].priority++;
                heap[i].waitSteps = 0;
                ht.update(heap[i].flightNo, heap[i].priority);
                cout << heap[i].flightNo << " has waited too long, priority raised to "
                     << priorityName(heap[i].priority) << endl;
                changed = true;
            }
        }
        if (changed){
            for (int i = n / 2; i >= 1; i--)
                heapifyDown(i);
        }
    }

    vector<Flight> getAll(){
        vector<Flight> list;
        for (int i = 1; i < (int)heap.size(); i++)
            list.push_back(heap[i]);
        return list;
    }

    void printHeapArray(){
        cout << "Heap array: ";
        for (int i = 1; i < (int)heap.size(); i++)
            cout << heap[i].flightNo << "(p" << heap[i].priority << ") ";
        cout << endl;
    }
};

class Runway{
public:
    int id;
    bool busy;
    int stepsLeft;
    queue<Flight> cleared;

    Runway(int runwayId){
        id = runwayId;
        busy = false;
        stepsLeft = 0;
    }
};

struct Action{
    int type;
    Flight flight;
    int runwayIndex;
    int oldPriority;
};

HashTable ht(101);
MaxHeap pq;
vector<Runway> runways;
stack<Action> undoStack;

int getNumber(){
    int x;
    while (!(cin >> x)){
        if (cin.eof()){
            cout << "\nInput ended. Program closed.\n";
            exit(0);
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please enter a number: ";
    }
    return x;
}

void printHeader(){
    cout << left << setw(8) << "Flight" << setw(11) << "Type" << setw(7) << "Time"
         << setw(11) << "Priority" << setw(6) << "Wait" << endl;
    cout << "-------------------------------------------" << endl;
}

void printFlight(Flight f){
    if (f.priority == 4) cout << "\033[31m";
    else if (f.priority == 3) cout << "\033[33m";
    cout << left << setw(8) << f.flightNo << setw(11) << f.type << setw(7) << f.time
         << setw(11) << priorityName(f.priority) << setw(6) << (currentStep - f.addedStep)
         << "\033[0m" << endl;
}

bool goesFirst(Flight x, Flight y, int mode){
    if (mode == 1) 
    return x.time <= y.time;
    if (mode == 2) 
    return x.flightNo <= y.flightNo;
    if (mode == 3){
        if (x.priority != y.priority) 
        return x.priority > y.priority;
        
        return x.time <= y.time;
    }
    return (currentStep - x.addedStep) >= (currentStep - y.addedStep);
}

void mergeParts(vector<Flight> &a, int low, int mid, int high, int mode){
    vector<Flight> temp;
    int i = low;
    int j = mid + 1;
    while (i <= mid && j <= high){
        if (goesFirst(a[i], a[j], mode)){
            temp.push_back(a[i]);
            i++;
        } else{
            temp.push_back(a[j]);
            j++;
        }
    }
    while (i <= mid){
        temp.push_back(a[i]);
        i++;
    }
    while (j <= high){
        temp.push_back(a[j]);
        j++;
    }
    for (int k = 0; k < temp.size(); k++)
        a[low + k] = temp[k];
}

void mergeSort(vector<Flight> &a, int low, int high, int mode){
    if (low >= high) return;
    int mid = (low + high) / 2;
    mergeSort(a, low, mid, mode);
    mergeSort(a, mid + 1, high, mode);
    mergeParts(a, low, mid, high, mode);
}

void showSorted(int mode){
    vector<Flight> list = pq.getAll();
    if (list.size() == 0){
        cout << "No flights are waiting.\n";
        return;
    }
    mergeSort(list, 0, list.size() - 1, mode);
    printHeader();
    for (int i = 0; i < list.size(); i++)
        printFlight(list[i]);
}

int findOnRunway(string fn){
    for (int i = 0; i < NUM_RUNWAYS; i++){
        if (runways[i].busy && runways[i].cleared.front().flightNo == fn)
            return i;
    }
    return -1;
}

void addFlight(){
    string fn;
    cout << "Flight number: ";
    cin >> fn;
    Flight temp;
    if (ht.search(fn, temp) || findOnRunway(fn) != -1){
        cout << "This flight number is already in the system. Flight not added.\n";
        return;
    }
    cout << "Type (1-Arrival, 2-Departure): ";
    int typeChoice = getNumber();
    if (typeChoice != 1 && typeChoice != 2){
        cout << "Invalid type. Flight not added.\n";
        return;
    }
    cout << "Scheduled time (e.g. 930): ";
    int time = getNumber();
    if (time < 0 || time > 2359 || time % 100 > 59){
        cout << "Invalid time. Flight not added.\n";
        return;
    }
    cout << "Priority (1-Normal, 2-Delayed, 3-Low Fuel, 4-Emergency): ";
    int priority = getNumber();
    if (priority < 1 || priority > 4){
        cout << "Invalid priority. Flight not added.\n";
        return;
    }
    string type = "ARRIVAL";
    if (typeChoice == 2) type = "DEPARTURE";
    Flight f(fn, type, time, priority);
    pq.insert(f);
    ht.insert(f);
    Action a;
    a.type = 3;
    a.flight = f;
    a.runwayIndex = -1;
    a.oldPriority = priority;
    undoStack.push(a);
    cout << "Flight added.\n";
}

void declareEmergency(){
    string fn;
    cout << "Flight number to declare emergency: ";
    cin >> fn;
    Flight f;
    if (!ht.search(fn, f)){
        cout << "Flight not found in the waiting list.\n";
        return;
    }
    if (f.priority == 4){
        cout << "This flight is already an emergency.\n";
        return;
    }
    Action a;
    a.type = 1;
    a.flight = f;
    a.runwayIndex = -1;
    a.oldPriority = f.priority;
    pq.reprioritize(fn, 4);
    ht.update(fn, 4);
    undoStack.push(a);
    cout << "Priority updated to EMERGENCY.\n";
}

void assignNextFlights(){
    currentStep++;
    cout << "\n--- Step " << currentStep << " ---\n";
    pq.age(ht);
    for (int i = 0; i < NUM_RUNWAYS; i++){
        if (runways[i].busy){
            runways[i].stepsLeft--;
            if (runways[i].stepsLeft == 0){
                cout << "Flight " << runways[i].cleared.front().flightNo
                     << " finished. Runway " << runways[i].id << " is free.\n";
                runways[i].cleared.pop();
                runways[i].busy = false;
            }
        }
    }
    if (pq.empty()){
        cout << "No flights are waiting.\n";
        return;
    }
    int assigned = 0;
    for (int i = 0; i < NUM_RUNWAYS; i++){
        if (!runways[i].busy && !pq.empty()){
            Flight f = pq.extractTop();
            Action a;
            a.type = 2;
            a.flight = f;
            a.runwayIndex = i;
            a.oldPriority = f.priority;
            undoStack.push(a);
            f.status = "ASSIGNED";
            ht.remove(f.flightNo);
            runways[i].cleared.push(f);
            runways[i].busy = true;
            runways[i].stepsLeft = RUNWAY_TIME;
            assigned++;
            cout << "Runway " << runways[i].id << " assigned to " << f.flightNo
                 << " (" << priorityName(f.priority) << ", waited "
                 << currentStep - f.addedStep << " steps)\n";
        }
    }
    if (assigned == 0)
        cout << "All runways are busy. " << pq.size() << " flights still waiting.\n";
}

void undoLast(){
    if (undoStack.empty()){
        cout << "Nothing to undo.\n";
        return;
    }
    Action a = undoStack.top();
    undoStack.pop();
    if (a.type == 1){
        if (pq.reprioritize(a.flight.flightNo, a.oldPriority)){
            ht.update(a.flight.flightNo, a.oldPriority);
            cout << "Emergency undone for " << a.flight.flightNo << ".\n";
        } else{
            cout << "Cannot undo, that flight is no longer waiting.\n";
        }
    } else if (a.type == 3){
        if (pq.removeFlight(a.flight.flightNo)){
            ht.remove(a.flight.flightNo);
            cout << "Adding of " << a.flight.flightNo
                 << " undone. Flight removed from the waiting list.\n";
        } else{
            cout << "Cannot undo, that flight is no longer waiting.\n";
        }
    } else{
        int r = a.runwayIndex;
        if (runways[r].busy && runways[r].cleared.front().flightNo == a.flight.flightNo){
            runways[r].cleared.pop();
            runways[r].busy = false;
            runways[r].stepsLeft = 0;
            Flight f = a.flight;
            f.status = "WAITING";
            f.waitSteps = 0;
            pq.insert(f);
            ht.insert(f);
            cout << f.flightNo << " taken off Runway " << runways[r].id
                 << " and put back in the waiting list.\n";
        } else{
            cout << "Cannot undo, that flight has already finished on the runway.\n";
        }
    }
}

void showRunways(){
    for (int i = 0; i < NUM_RUNWAYS; i++){
        cout << "Runway " << runways[i].id << ": ";
        if (runways[i].busy)
            cout << "BUSY with " << runways[i].cleared.front().flightNo
                 << " (" << runways[i].stepsLeft << " step(s) left)\n";
        else
            cout << "FREE\n";
    }
}

void searchFlight(){
    string fn;
    cout << "Flight number: ";
    cin >> fn;
    Flight f;
    if (ht.search(fn, f)){
        cout << "Found: " << f.flightNo << ", " << f.type << ", time " << f.time
             << ", " << priorityName(f.priority) << ", status " << f.status << endl;
    } else if (findOnRunway(fn) != -1){
        cout << fn << " is on Runway " << runways[findOnRunway(fn)].id << ".\n";
    } else{
        cout << "Flight not found.\n";
    }
}

void compareOnce(int n){
    int tableSize = 1009;
    HashTable chain(tableSize);
    ProbingTable probe(tableSize);
    vector<string> names;
    for (int i = 0; i < n; i++){
        string name = "FL" + to_string(1000 + i * 7);
        names.push_back(name);
        Flight f(name, "ARRIVAL", 900, 1);
        chain.insert(f);
        probe.insert(f);
    }
    int chainSteps = 0;
    int probeSteps = 0;
    for (int i = 0; i < n; i++){
        chainSteps += chain.searchSteps(names[i]);
        probeSteps += probe.searchSteps(names[i]);
    }
    cout << fixed << setprecision(2);
    cout << left << setw(8) << n << setw(8) << (double)n / tableSize
         << setw(12) << chain.collisions << setw(12) << probe.collisions
         << setw(14) << chain.longestChain() << setw(14) << probe.extraProbes
         << setw(12) << (double)chainSteps / n << setw(12) << (double)probeSteps / n << endl;
}

void compareHashing(){
    cout << "Table size is 1009 for both methods\n";
    cout << left << setw(8) << "Flights" << setw(8) << "Load" << setw(12) << "Chain coll."
         << setw(12) << "Probe coll." << setw(14) << "Longest chain" << setw(14) << "Extra probes"
         << setw(12) << "Chain avg" << setw(12) << "Probe avg" << endl;
    cout << "---------------------------------------------------------------------------------------\n";
    compareOnce(250);
    compareOnce(500);
    compareOnce(900);
    cout << "Avg = average steps needed to find one flight\n";
}

void performanceTest(){
    int sizes[3] ={100, 1000, 10000};
    cout << fixed << setprecision(3);
    cout << left << setw(10) << "Flights" << setw(20) << "Heap insert (ms)"
         << setw(20) << "Heap extract (ms)" << setw(20) << "Hash search (ms)" << endl;
    cout << "------------------------------------------------------------\n";
    for (int s = 0; s < 3; s++){
        int n = sizes[s];
        vector<Flight> flights;
        for (int i = 0; i < n; i++){
            Flight f("FL" + to_string(i), "ARRIVAL", rand() % 2400, rand() % 4 + 1);
            flights.push_back(f);
        }
        MaxHeap testHeap;
        HashTable testTable(1009);

        clock_t start = clock();
        for (int i = 0; i < n; i++)
            testHeap.insert(flights[i]);
        clock_t end = clock();
        double insertTime = (double)(end - start) * 1000 / CLOCKS_PER_SEC;

        start = clock();
        while (!testHeap.empty())
            testHeap.extractTop();
        end = clock();
        double extractTime = (double)(end - start) * 1000 / CLOCKS_PER_SEC;

        for (int i = 0; i < n; i++)
            testTable.insert(flights[i]);
        Flight found;
        start = clock();
        for (int i = 0; i < n; i++)
            testTable.search(flights[i].flightNo, found);
        end = clock();
        double searchTime = (double)(end - start) * 1000 / CLOCKS_PER_SEC;

        cout << left << setw(10) << n << setw(20) << insertTime
             << setw(20) << extractTime << setw(20) << searchTime << endl;
    }
    cout << "Times are for doing the operation on all the flights\n";
}

int main(){
    for (int i = 1; i <= NUM_RUNWAYS; i++)
        runways.push_back(Runway(i));

    int choice = -1;
    while (choice != 0){
        cout << "\n---- Airport Runway Scheduler ----\n";
        cout << "1. Add flight\n";
        cout << "2. Declare emergency\n";
        cout << "3. Assign next flights\n";
        cout << "4. Undo last action\n";
        cout << "5. Show waiting list\n";
        cout << "6. Show report (sorted)\n";
        cout << "7. Show heap array\n";
        cout << "8. Show runway status\n";
        cout << "9. Search flight\n";
        cout << "10. Compare chaining and probing\n";
        cout << "11. Performance test\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        choice = getNumber();

        if (choice == 1) addFlight();
        else if (choice == 2) declareEmergency();
        else if (choice == 3) assignNextFlights();
        else if (choice == 4) undoLast();
        else if (choice == 5) showSorted(3);
        else if (choice == 6){
            cout << "Sort by (1-Time, 2-Flight number, 3-Priority, 4-Waiting time): ";
            int mode = getNumber();
            if (mode < 1 || mode > 4)
                cout << "Invalid sort option.\n";
            else
                showSorted(mode);
        }
        else if (choice == 7) pq.printHeapArray();
        else if (choice == 8) showRunways();
        else if (choice == 9) searchFlight();
        else if (choice == 10) compareHashing();
        else if (choice == 11) performanceTest();
        else if (choice != 0) cout << "Invalid choice.\n";
    }
    cout << "Program ended.\n";
    return 0;
}