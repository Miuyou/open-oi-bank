#include <bits/stdc++.h>
using namespace std;
string s;
int pairAt(int i)
{
    return s[i] == 'R' && s[i + 1] == 'L';
}
int main()
{
    int n, q;
    cin >> n >> q >> s;
    s = " " + s + " ";
    int a = 0, b = 0;
    for (int i = 1; i <= n; ++i)
    {
        a += s[i] == 'L';
        b += pairAt(i);
    }
    while (q--)
    {
        int i;
        char c;
        cin >> i >> c;
        a -= s[i] == 'L';
        b -= pairAt(i - 1) + pairAt(i);
        s[i] = c;
        a += s[i] == 'L';
        b += pairAt(i - 1) + pairAt(i);
        cout << n - b << ' ' << n - b + a << '\n';
    }
}
