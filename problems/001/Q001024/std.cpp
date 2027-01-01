#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    int edit = 0, disk = 0, exe = -1, ok = 1, good = 1;
    while (n--)
    {
        char op;
        cin >> op;
        if (op == 'E')
        {
            ++edit;
            cin >> ok;
        }
        else if (op == 'S')
        {
            disk = edit;
            good = ok;
        }
        else if (op == 'B')
        {
            if (good)
                exe = disk;
        }
        else
            cout << exe << '\n';
    }
}
