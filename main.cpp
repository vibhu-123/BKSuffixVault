#include <bits/stdc++.h>
#include "Suffix_tree.hpp"
#include "PatternSearch.hpp"
#include "bloom.hpp"
#include "BK_Tree.hpp"

using namespace std;

int main() {
    vector<string> Items;             // A vector to store items
    bool bitarray[1000] = {false};    // Bloom filter
    int arrSize = 1000;
    int pos[100];                     // To store suffix positions
    BkNode* RootNode;                 // Root of BK tree
    string s1 = "";                   // Stores orders

    cout << "Welcome to the Grocery Store!\n";

label:
    cout << "Please choose:\n-1 for consumer end\n-2 for seller end\n-3 exit\n";
    int x;
    cin >> x;

    if (x == 1) { // Consumer
        string name, item;
        cout << "Please enter your name: ";
        cin >> name;
        cout << "Enter items you want (enter 'end' when done): ";

        while (true) {
            cin >> item;
            if (item == "end") break;

            RootNode = ReturnBNode();
            vector<string> match = getSimilarWords(*RootNode, item);
            int found = 0;

            for (auto &m : match) {
                if (m == item) found = 1;
                cout << "The item seems to be present in the store\n";
            }

            if (!found && !match.empty()) {
                cout << "It seems you misspelled. Enter the Index of the one you want:\n";
                for (size_t i = 0; i < match.size(); i++)
                    cout << i + 1 << ". " << match[i] << endl;

                int index;
                cin >> index;
                item = match[index - 1];
            } else if (match.empty()) {
                cout << "No such item or close match found.\n";
            }

            if (!match.empty())
                s1.append(name + to_string(name.length()) + item);
        }

        cout << "Thank you " << name << "!\n";
        goto label;
    } 
    else if (x == 2) { // Seller
        cout << "Please choose an operation:\n-1 for Updating Item\n-2 for Searching Item\n";
        int op2;
        cin >> op2;

        if (op2 == 1) {
            string s2;
            cout << "Enter the Item name: ";
            cin >> s2;

            if (insert(bitarray, arrSize, s2)) {
                Items.push_back(s2);
                BkNode NodeOp2 = createNode(Items.back());
                RootNode = ReturnBNode();
                addNode(*RootNode, NodeOp2);
            }
        } else if (op2 == 2) {
            s1 += "$"; // End marker
            int z = s1.size();
            char Text[z + 1];
            strcpy(Text, s1.c_str()); // Null-terminated C string

            buildSuffixTree(Text);

            cout << "-1 To display Receipt\n-2 To Search\n";
            int h;
            cin >> h;
            string hero;

            if (h == 2) {
                cout << "Enter the Item to be Searched: ";
                cin >> hero;
            }

            for (auto x : Items) {
                if (h == 2) x = hero;

                int y = 0;
                int len = x.length();
                char Temp2[len + 1];
                strcpy(Temp2, x.c_str());

                SNode* root = returnRoot();
                checkForSubString(Temp2, root, Text, pos);

                cout << "\nThe Following have ordered " << x << ": ";

                while (pos[y] != -1) {
                    int num = Text[pos[y] - 1] - '0';
                    int num2 = Text[pos[y] - 2] - '0';
                    int found = 0;

                    if (num2 >= 0 && num2 <= 9) {
                        found = 1;
                        num = 10 * num2 + num;
                    }

                    for (int g = pos[y] - 1 - found - num; g < pos[y] - 1 - found; g++)
                        cout << Text[g];

                    cout << " ";
                    y++;
                }

                cout << "\n------\n\n";
                if (h == 2) break;
            }

            s1.pop_back(); // remove $
        }

        goto label;
    }

    return 0;
}
