#include <bits/stdc++.h>
using namespace std;
int main()
{
    int b;
    long long x;
    cin >> b >> x;
    string s;
    while (x)
    {
        --x;
        s += 'A' + x % b;
        x /= b;
    }
    reverse(s.begin(), s.end());
    cout << s;
}
