#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int s[N];
set<int> pos;
int main()
{
    int n, q;
    string a, b;
    cin >> n >> q >> a >> b;
    for (int i = 1; i <= n; ++i)
    {
        s[i] = a[i - 1] + b[i - 1] - 2 * '0';
        if (s[i] != 9)
            pos.insert(i);
    }
    while (q--)
    {
        char op;
        int p;
        cin >> op >> p;
        if (op == 'Q')
        {
            auto it = pos.upper_bound(p);
            int carry = it != pos.end() && s[*it] >= 10;
            cout << (s[p] + carry) % 10 << "\n";
        }
        else
        {
            char d;
            cin >> d;
            char &old = (op == 'A' ? a[p - 1] : b[p - 1]);
            s[p] += d - old;
            old = d;
            if (s[p] == 9)
                pos.erase(p);
            else
                pos.insert(p);
        }
    }
}
