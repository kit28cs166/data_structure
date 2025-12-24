 	PROGRAM 	 
 
#include <iostream> 
#include <vector> #include <algorithm> using namespace std; 
 
struct Task { 
    int id;         
    int deadline;   
    int duration;   
 
// Comparator  
bool compare(Task a, Task b) {     return a.deadline < b.deadline; 
} 
 
int main() {     int n; 
    cout << "Enter number of tasks: ";     cin >> n; 
 
    vector<Task> tasks(n);     for (int i = 0; i < n; i++) { 
        cout << "\nEnter details of Task " << i + 1 << ":\n";         cout << "Task ID: "; 

		        cin >> tasks[i].id;         cout << "Deadline: ";         cin >> tasks[i].deadline; 
        cout << "Duration (1 time slot recommended): ";         cin >> tasks[i].duration; 
    } 
 
     
    sort(tasks.begin(), tasks.end(), compare);     int maxDeadline = 0;     for (auto t : tasks)         if (t.deadline > maxDeadline)             maxDeadline = t.deadline; 
 
    vector<int> slot(maxDeadline + 1, -1); // -1 = empty slot 
 
    for (int i = 0; i < n; i++) { 
        for (int j = tasks[i].deadline; j > 0; j--) {             if (slot[j] == -1) {                 slot[j] = tasks[i].id;                 break; 
            } 
        } 
    } 
 
    cout << "\nTask Scheduling Result:\n";     for (int i = 1; i <= maxDeadline; i++) {         if (slot[i] != -1) 
            cout << "Time Slot " << i << " → Task " << slot[i] << endl;         else 
            cout << "Time Slot " << i << " → (Free)\n"; 
    } 
 
    cout << "\nUnassigned Tasks (if any): ";     bool allAssigned = true;     for (auto t : tasks) {         bool assigned = false;         for (auto s : slot)             if (s == t.id)                 assigned = true;         if (!assigned) { 
            cout << "Task " << t.id << " ";             allAssigned = false; 
        } 
    } 
    if (allAssigned) cout << "None";     cout << endl; 
 
    return 0; 
} 