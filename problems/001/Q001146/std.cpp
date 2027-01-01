#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long p, h;
    cin >> p >> h;
    int cnt = 0;
    do
    {
        p /= 2;
        ++cnt;
    } while (p > h);
    cout << cnt << ' ' << p;
}
