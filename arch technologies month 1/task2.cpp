#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
using namespace std;
struct Task 
{
    string description;
    string category;
    bool completed;
    string serialize() const 
    {
        return description + "|" + category + "|" + (completed ? "1" : "0");
    }
    static Task deserialize(const string& data) {
        Task task;
        stringstream ss(data);
        getline(ss, task.description, '|');
        getline(ss, task.category, '|');
        string status;
        getline(ss, status, '|');
        task.completed = (status == "1");
        return task;
    }
};
vector<Task> tasks;
const string filename = "todo_list.txt";
void saveToFile() 
{
    ofstream file(filename);
    for (const Task& task : tasks) {
        file << task.serialize() << endl;
    }
    file.close();
}
void loadFromFile() {
    tasks.clear();
    ifstream file(filename);
    string line;
    while (getline(file, line)) {
        tasks.push_back(Task::deserialize(line));
    }
    file.close();
}
void addTask() 
{
    Task task;
    cout << "Enter task description: ";
    cin.ignore();
    getline(cin, task.description);
    cout << "Enter task category (e.g., Work, Personal): ";
    getline(cin, task.category);
    task.completed = false;
    tasks.push_back(task);
    cout << "Task added!\n";
}
void viewTasks(bool onlyPending = false, const string& categoryFilter = "") 
{
    int count = 0;
    for (size_t i = 0; i < tasks.size(); ++i) {
        if (onlyPending && tasks[i].completed) continue;
        if (!categoryFilter.empty() && tasks[i].category != categoryFilter) continue;

        cout << i + 1 << ". [" << (tasks[i].completed ? "?" : " ") << "] "
             << tasks[i].description << " (" << tasks[i].category << ")\n";
        count++;
    }
    if (count == 0) cout << "No tasks to display.\n";
}
void removeTask() 
{
    int index;
    cout << "Enter task number to remove: ";
    cin >> index;
    if (index > 0 && index <= tasks.size()) {
        tasks.erase(tasks.begin() + index - 1);
        cout << "Task removed!\n";
    } else {
        cout << "Invalid task number.\n";
    }
}
void markCompleted() 
{
    int index;
    cout << "Enter task number to mark as completed: ";
    cin >> index;
    if (index > 0 && index <= tasks.size()) 
    {
        tasks[index - 1].completed = true;
        cout << "Task marked as completed!\n";
    } else {
        cout << "Invalid task number.\n";
    }
}
void filterByCategory() 
{
    string cat;
    cout << "Enter category to filter: ";
    cin.ignore();
    getline(cin, cat);
    viewTasks(false, cat);
}
void menu() {
    int choice;
    do {
        cout << "\n==== TO-DO LIST MENU ====\n";
        cout << "1. View all tasks\n";
        cout << "2. View pending tasks\n";
        cout << "3. Add a task\n";
        cout << "4. Remove a task\n";
        cout << "5. Mark task as completed\n";
        cout << "6. Filter tasks by category\n";
        cout << "7. Exit\n";
        cout << "Choose an option: ";
        cin >> choice;
        switch (choice) 
        {
            case 1: viewTasks(); 
            break;
            case 2: viewTasks(true); 
            break;
            case 3: addTask(); 
            break;
            case 4: removeTask(); 
            break;
            case 5: markCompleted(); 
            break;
            case 6: filterByCategory(); 
            break;
            case 7: saveToFile(); 
            cout<<"List saved. Goodbye!\n"; 
            break;
            default: 
            cout<<"Invalid choice. Try again.\n";
        }
    } while (choice!=7);
}
int main() 
{
    loadFromFile();  // Load existing tasks
    menu();          // Start the menu loop
    return 0;
}
