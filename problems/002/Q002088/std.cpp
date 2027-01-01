#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long p, q;
    int k;
    cin >> p >> q >> k;
    string s;
    while (k--)
    {
        p *= 2;
        if (p >= q)
        {
            s += '1';
            p -= q;
        }
        else
            s += '0';
    }
    cout << s << "\n"
         << (p ? "LESS" : "EXACT");
}
