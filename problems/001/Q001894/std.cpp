#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    long long b, r = 0;
    cin >> s >> b;
    for (char c : s)
        r = (r * 10 + c - '0') % b;
    cout << gcd(b, r);
}
