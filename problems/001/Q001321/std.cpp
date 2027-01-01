#include <bits/stdc++.h>
using namespace std;
union Data
{
    long long num;
    char ch;
};
struct Box
{
    char type;
    Data value;
} box[200005];

int main()
{
    int n, q;
    cin >> n >> q;
    while (q--)
    {
        char op;
        int i;
        cin >> op >> i;
        if (op == 'I')
        {
            long long x;
            cin >> x;
            box[i].value.num = x;
            box[i].type = op;
        }
        else if (op == 'C')
        {
            char c;
            cin >> c;
            box[i].value.ch = c;
            box[i].type = op;
        }
        else
        {
            char t;
            cin >> t;
            if (!box[i].type)
                cout << "EMPTY\n";
            else if (box[i].type != t)
                cout << "TYPE\n";
            else if (t == 'I')
                cout << box[i].value.num << '\n';
            else
                cout << box[i].value.ch << '\n';
        }
    }
}
