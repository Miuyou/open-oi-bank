#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long x;
    cin >> x;
    string s;
    do
    {
        int r = (x % 2 + 2) % 2;
        s += '0' + r;
        x = (x - r) / (-2);
    } while (x);
    reverse(s.begin(), s.end());
    cout << s;
}
