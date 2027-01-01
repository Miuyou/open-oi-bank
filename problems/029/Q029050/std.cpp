#include <bits/stdc++.h>
using namespace std;
int main()
{
    int t;
    cin >> t;
    while (t--)
    {
        string op, a, b;
        long long x, y;
        cin >> op >> a >> x >> b >> y;
        if (op == "SWAP" && (a.size() != 1 || b.size() != 1))
        {
            cout << "NO\n";
            continue;
        }
        cout << (a.back() == b.back() ? "OK " : "FIX ");
        if (op == "MIN")
            cout << min(x, y) << "\n";
        else if (op == "MAX")
            cout << max(x, y) << "\n";
        else
        {
            swap(x, y);
            cout << x << " " << y << "\n";
        }
    }
}
