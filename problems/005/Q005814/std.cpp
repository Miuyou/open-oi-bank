#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long k;
    int d;
    cin >> k >> d;
    string s;
    while (k)
    {
        s += char('0' + k % 2 * d);
        k /= 2;
    }
    reverse(s.begin(), s.end());
    cout << s;
}
