#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long a = 0, b = 0, c = 0, x = 0, y = 0, z = 0, t = 0;
    cin >> n;
    while (n--)
    {
        string s;
        cin >> s;
        bool u = s[0] == '1', v = s[1] == '1', w = s[2] == '1';
        a += u;
        b += v;
        c += w;
        x += u && v;
        y += v && w;
        z += u && w;
        t += u && v && w;
    }
    cout << a * b * c - x * c - y * a - z * b + 2 * t << "\n";
}
