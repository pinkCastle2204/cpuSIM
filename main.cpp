#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <queue>
#include <unordered_set>

using namespace std;

struct Task
{
    string id;
    int burst;
    vector<string> mem;
};

int main()
{
    vector<Task> tasks;

    ifstream fin("input_task2.txt");

    string line;

    while(getline(fin,line)){
        stringstream ss(line);

        Task t;
        string temp;

        ss >> temp; // TASK
        ss >> t.id;

        ss >> temp; // BURST
        ss >> t.burst;

        ss >> temp; // MEM

        while(ss >> temp)
            t.mem.push_back(temp);

        tasks.push_back(t);
    }

    queue<string> L1,L2,L3;

    unordered_set<string> s1,s2,s3;

    int ramAccess = 0;
    int cycle = 1;

    for(auto &t : tasks){
        int memIndex = 0;

        while(t.burst > 0){
            string block =
                t.mem[memIndex % t.mem.size()];

            memIndex++;

            cout << "\nCycle " << cycle++ << "\n";
            cout << "Running: " << t.id << "\n";
            cout << "Requesting: " << block << "\n";

            if(s1.count(block)){
                cout << "L1 HIT\n";
            }
            else if(s2.count(block)){
                cout << "L2 HIT\n";

                if(!s1.count(block)){
                    if(L1.size() >= 32){
                        s1.erase(L1.front());
                        L1.pop();
                    }

                    L1.push(block);
                    s1.insert(block);
                }
            }
            else if(s3.count(block)){
                cout << "L3 HIT\n";

                if(!s1.count(block)){
                    if(L1.size() >= 32){
                        s1.erase(L1.front());
                        L1.pop();
                    }

                    L1.push(block);
                    s1.insert(block);
                }
            }
            else{
                cout << "RAM ACCESS\n";

                ramAccess++;

                if(L1.size() >= 32){
                    s1.erase(L1.front());
                    L1.pop();
                }

                L1.push(block);
                s1.insert(block);

                if(L2.size() >= 128){
                    s2.erase(L2.front());
                    L2.pop();
                }

                L2.push(block);
                s2.insert(block);

                if(L3.size() >= 512){
                    s3.erase(L3.front());
                    L3.pop();
                }

                L3.push(block);
                s3.insert(block);
            }

            cout << "L1: [";{
                queue<string> q = L1;
                while(!q.empty()){
                    cout << q.front();
                    q.pop();
                    if(!q.empty()) cout << " ";
                }
            }
            cout << "]\n";

            cout << "L2: [";{
                queue<string> q = L2;
                while(!q.empty()){
                    cout << q.front();
                    q.pop();
                    if(!q.empty()) cout << " ";
                }
            }
            cout << "]\n";

            cout << "L3: [";{
                queue<string> q = L3;
                while(!q.empty()){
                    cout << q.front();
                    q.pop();
                    if(!q.empty()) cout << " ";
                }
            }
            cout << "]\n";

            t.burst--;
        }
    }

    cout << "\n=== FINAL RESULTS ===\n";
    cout << "Scheduler: FCFS\n";
    cout << "Tasks Completed: " << tasks.size() << "\n";
    cout << "RAM Accesses: " << ramAccess << "\n";

    return 0;
}