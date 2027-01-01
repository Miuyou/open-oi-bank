#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q, h = 0, r = 0;
    cin >> q;
    vector<int> a;
    while (q--)
    {
        char op;
        cin >> op;
        if (op == 'R')
        {
            int k;
            cin >> k;
            a.reserve(k);
            r = max(r, k);
        }
        else if (op == 'S')
        {
            int k;
            cin >> k;
            a.resize(k);
        }
        else if (op == 'A')
        {
            int x;
            cin >> x;
            a.push_back(x);
        }
        else
        {
            int i, x;
            cin >> i >> x;
            if (i < (int)a.size())
            {
                cout << "OK " << a[i] << "\n";
                a[i] = x;
            }
            else if (i < h)
            {
                cout << "REMOVED\n";
            }
            else if (i < r)
            {
                cout << "RESERVED\n";
            }
            else
            {
                cout << "UNSEEN\n";
            }
        }
        h = max(h, (int)a.size());
    }
}
