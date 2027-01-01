#include <bits/stdc++.h>
using namespace std;
long long pos(const string &s)
{
    long long ans = 0, p = 1;
    for (char c : s)
    {
        if (c == 'B')
            ans = 2 * p - 1 - ans;
        if (c == 'C')
            ans += 2 * p;
        p *= 3;
    }
    return ans;
}
int main()
{
    string a, b;
    cin >> a >> b;
    cout << abs(pos(a) - pos(b));
}
