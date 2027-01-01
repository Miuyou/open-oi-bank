#include <bits/stdc++.h>
using namespace std;
int disk[200005];

int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> disk[i];
    int id = 1, val = disk[1], fail = 0;
    while (q--)
    {
        string op;
        cin >> op;
        if (op == "save")
            disk[id] = val;
        else if (op == "edit")
            cin >> val;
        else
        {
            int x;
            cin >> x;
            if (op == "open" && val != disk[id])
                ++fail;
            else
            {
                id = x;
                val = disk[x];
            }
        }
    }
    cout << fail << ' ' << id << ' ' << val << '\n';
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cout << ' ';
        cout << disk[i];
    }
}
