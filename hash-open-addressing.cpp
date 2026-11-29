#include <iostream>
#include <string.h>
using namespace std;

int gcd(int a, int b)
{
    while (b != 0)
    {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

enum State {
    occupied,
    deleted,
    unoccupied
};

struct Pair
{
    char key[30];
    char val[30];
    State state;
};

class HashTable
{
    private:
        Pair table[10];
        int size;

    public:
        HashTable(int size)
        {
            this->size = size;
            for (int i = 0; i < size; ++i)
                table[i].state = unoccupied;
        }

        ~HashTable(){}

        int hashFunction(char key[])
        {
            int sum = 0;
            while (*key)
            {
                sum += (*key);
                ++key;
            }
            return sum % this->size;
        }

        // int hashFunctionIndexing(char key[])
        // {
        //     return 1 + (strlen(key) % (this->size - 1));
        // }
        int hashFunctionIndexing(char key[])
        {
            int step = 1 + (strlen(key) % (this->size - 1));

            while (gcd(step, this->size) != 1)
                step++;

            if (step >= this->size)
                step = 1;

            return step;
        } 

        void insert(char key[], char value[])
        {
            if (strlen(value) >= 30 || strlen(key) >= 30)
            {
                cout << "Key or value is too long.\n";
                return;
            }
            
            Pair* existing = search(key);
            if (existing)
            {
                strcpy(existing->val, value);
                return;
            }

            int initial_index;
            int index = initial_index = hashFunction(key);
            int step = hashFunctionIndexing(key);
            int i = 1;
            while (i <= size)
            {
                if (table[index].state != occupied)
                    break;
 
                index = (initial_index + i * step) % size;
                ++i;
            }
            if (i > size)
            {
                cout << "The table is full.\n";
                return ;
            }
            strcpy(table[index].key, key);
            strcpy(table[index].val, value);
            table[index].state = occupied;
        }

        Pair* search(char key[])
        {
            int initial_index;
            int index = initial_index = hashFunction(key);
            int step = hashFunctionIndexing(key);
            int i = 1;
            while (i <= size)
            {
                if (table[index].state == deleted || (table[index].state == occupied && strcmp(table[index].key, key)))
                {
                    index = (initial_index + i * step) % size;
                    ++i;
                    continue;
                }
                if (table[index].state == unoccupied)
                    return nullptr;

                if (table[index].state == occupied && !strcmp(table[index].key, key))
                    return &table[index];

                ++i;
            }
            return nullptr;
        }


        void remove(char key[])
        {
            int initial_index;
            int index = initial_index = hashFunction(key);
            int step = hashFunctionIndexing(key);
            int i = 1;
            while (i <= size)
            {
              if (table[index].state == deleted || (table[index].state == occupied && strcmp(table[index].key, key)))
                {
                    index = (initial_index + i * step) % size;
                    ++i;
                    continue;
                }
                if (table[index].state == unoccupied)
                {
                    cout << "No key '"<<key<<"' was found.\n";
                    return ;
                }
                if (table[index].state == occupied && !strcmp(table[index].key, key))
                {
                    table[index].state = deleted;
                    return;
                }
                ++i;
            }
        }

        void update(char key[], char new_val[])
        {
            if (strlen(new_val) >= 30)
            {
                cout << "Value is too long.\n";
                return;
            }
            Pair* to_update = search(key);
            if (to_update)
                strcpy(to_update->val, new_val);
            else
                cout << "No key '"<<key<<"' was found.\n";
        }

        void print()
        {
            for (int i = 0; i < size; ++i)
            {
                if (table[i].state == occupied)
                    cout<<"table["<<i<<"]: { "<<table[i].key<<", "<<table[i].val<<" } "<<endl;
                else if (table[i].state == deleted)
                    cout<<"table["<<i<<"]: DELETED"<<endl;
                else if (table[i].state == unoccupied)
                    cout<<"table["<<i<<"]: EMPTY"<<endl; 
            }
        }

        double get_load_factor()
        {
            double occupied_count = 0;
            for(int i = 0; i< size; ++i)
                if (table[i].state == occupied)
                    ++occupied_count;
            return occupied_count / size;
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
    while (size < 2 || size > 10);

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
                    Pair *found = hash.search(key);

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