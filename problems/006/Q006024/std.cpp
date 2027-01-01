#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long x, s;
    cin >> x >> s;
    if (x > s || (s - x) % 2)
        cout << -1;
    else if (x == s)
        cout << (x ? 1 : 0);
    else
        cout << (((s - x) / 2 & x) ? 3 : 2);
}
