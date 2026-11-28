#include <iostream>
#include <string.h>
using namespace std;

struct Node
{
    char key[30];
    char val[30];
    Node *next;
};

class HashTable
{
    private:
        Node* table[10];
        int size;

    public:
        HashTable(int size)
        {
            this->size = size;
            for (int i = 0; i < size; ++i)
                table[i] = nullptr;
        }

        ~HashTable()
        {
            for(int i = 0; i < size; ++i)
            {
                Node *oxak = table[i];
                while (oxak)
                {
                    Node *temp = oxak;
                    oxak = oxak->next;
                    delete temp;
                }
            }    
        }

        int hashFunction(char key[])
        {
            char *p = key;
            int sum = 0;
            while (*p)
            {
                sum += (*p);
                ++p;
            }
            return sum % this->size;
        }

        void insert(char key[], char value[])
        {
            if (strlen(key) >= 30 || strlen(value) >= 30)
            {
                cout << "Key or value is too long.\n";
                return;
            }
            if (search(key))
            {
                cout<<"Key "<<key<<" already exists.\n";
                return;
            }
            int index = hashFunction(key);
            Node *new_node = new Node;
            strcpy(new_node->key, key);
            strcpy(new_node->val, value);
            new_node->next = nullptr;
            if (!table[index])
            {
                table[index] = new_node;
                return ;
            }

            Node *p = table[index];
            while (p->next)
                p = p->next;
            p->next = new_node;
        }

        Node* search(char key[])
        {
            int index = hashFunction(key);
            Node *to_find = table[index];
            while (to_find && strcmp(to_find->key, key) != 0)
                to_find = to_find->next;

            return to_find;
        }


        void remove(char key[])
        {
            int index = hashFunction(key);

            Node *prev = nullptr;
            Node *to_del = table[index];

            while (to_del && strcmp(to_del->key, key) != 0)
            {
                prev = to_del;
                to_del = to_del->next;
            }

            if (!to_del)
            {
                cout<<"No value with the key "<<key<<" was found.\n";
                return ;
            }

            if (!prev)
                table[index] = to_del->next;
            else
                prev->next = to_del->next;
            
            delete to_del;
        }


        void update(char key[], char new_val[])
        {
            if (strlen(new_val) >= 30)
            {
                cout << "Value is too long.\n";
                return;
            }
            Node *to_update = search(key);
            if (to_update)
                strcpy(to_update->val, new_val);
            else
                cout << "Key was not found.\n";
        }

        void print()
        {
            Node *p;
            for (int i = 0; i < size; ++i)
            {
                cout << "table["<<i<<"]: ";
                p = table[i];
                if (!p)
                {
                    cout<< "Empty" << endl;
                    continue;
                }
                while (p)
                {
                    cout << "{" << p->key << ": "<< p->val <<  "} ";
                    p = p->next;
                }
                cout << endl;
            }
        }
};


int main()
{
    int size;
    do
    {
        cout << "Enter hash table size (1-10): ";
        cin >> size;
    }
    while (size < 1 || size > 10);

    HashTable hash(size);

    int c;
    char key[30];
    char value[30];

    do
    {
        cout << "\nHASH TABLE MENU\n";
        cout << "1. Insert\n";
        cout << "2. Search\n";
        cout << "3. Remove\n";
        cout << "4. Update\n";
        cout << "5. Print\n";
        cout << "0. Exit\n";
        cout<<"\nYour option: ";
        cin >> c;
        cout << endl;
        switch (c)
        {
            case 1:
                cout << "Enter key: ";
                cin >> key;
                cout << "Enter value: ";
                cin >> value;
                hash.insert(key, value);
                break;
            case 2:
                cout << "Enter key to search: ";
                cin >> key;

                {
                    Node *found = hash.search(key);

                    if (found)
                        cout << "Key: " << found->key<< ", Value: " << found->val << endl;
                    else
                        cout << "Key was not found.\n";
                }
                break;

            case 3:
                cout << "Enter key to remove: ";
                cin >> key;
                hash.remove(key);
                break;

            case 4:
                cout << "Enter key: ";
                cin >> key;
                cout << "Enter new value: ";
                cin >> value;
                hash.update(key, value);
                break;

            case 5:
                hash.print();
                break;

            case 0:
                break;

            default:
                cout << "Invalid option.\n";
        }

    } while (c != 0);

    return 0;
}