#include <bits/stdc++.h>
using namespace std;
int main()
{
    int m, s, d, t;
    cin >> m >> s >> d >> t;
    int x = s, cnt = 0;
    do
    {
        x = (x + d) % m;
        ++cnt;
    } while (x != s && x != t);
    cout << (x == t ? cnt : -1);
}
