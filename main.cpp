/*--------- todolist with the linked list --------*/
#include<bits/stdc++.h>
using namespace std;

typedef struct node{
    string task;
    node* next;
}Node;

int main() {
    int option;
    int index;
    int global_index = 0; //points the length of the linked list 
    string str;

    Node* head = NULL;
    Node* temp = NULL;

    fstream myFile; //making file instance 

    myFile.open("Task.txt", ios::in); //opening the input file 
    string line;
    if(myFile.is_open()) { //task allocating from file to the linked-list 
        while(getline(myFile, line)) {
            Node* new_node = new Node();
            new_node->task = line;
            new_node->next = NULL;

            if(head == NULL) {
                head = new_node;
                temp = head;
            }else {
                temp->next = new_node;
                temp = temp->next;
            }
        }
        myFile.close();
    }
    while(true) {
        cout<<"enter the input\n1)Add the task \n2)Mark Task as complete\n3)view\n4)Exit\n";
        cin >> option;

        switch(option) {
            case 1: {
                cout<<"enter the task"<<endl;
                cin.ignore(); //it flush out the remianing \n when we enter something
                getline(cin, str); //even takes the space 
                Node* new_node = new Node();
                new_node->task = str;
                new_node->next = NULL;
                global_index += 1; //to keep the count of the task 
                if(head == NULL) {
                    head = new_node;
                    temp = head;
                }else {
                    temp->next = new_node;
                    temp = temp->next;
                }
                break;
            }
            case 2: {
                if(head == NULL) {
                    cout << "List is empty \n";
                    break;
                }
                cout << "enter the Number" <<endl;
                cin >> index;
                Node* remove_node = head;
                Node* back_ptr = NULL;
                if(index == 1) {
                    head = head->next;
                }else {
                    int i = 1;
                    while(i <= global_index  && i != index) {
                        back_ptr = remove_node;
                        remove_node = remove_node->next;
                        i++;
                    }
                    back_ptr->next = remove_node->next;
                }
                delete remove_node;
                if(head == NULL) {
                    temp = NULL; //list is empty 
                }
                global_index -= 1;
                break;
            }
            case 3: {
                if(head == NULL) {
                    cout<<"List is empty\n";
                    break;
                }
                Node* ptr = head;
                int i = 1;
                cout<<"\t\t\tTodays Task"<<endl;
                cout<<"------------------------------------------------"<<endl;
                while(ptr) {
                    cout << "\t\t\t" << i << ") " << ptr->task<<endl;
                    i++;
                    ptr = ptr->next;
                }
                cout<<"------------------------------------------------"<<endl;
                break;
            }
            case 4: {
                exit(0);
            }
                
        }
        myFile.open("Task.txt", ios::out);
        if(myFile.is_open()) {
            Node* ptr = head;
            while(ptr) {
                myFile << ptr->task<<endl;
                ptr = ptr->next;
            }
            myFile.close();
        }
        
        cout<<endl;
    }
}