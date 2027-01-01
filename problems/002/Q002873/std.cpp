#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int f[N];
string s;
int main()
{
    int g;
    cin >> s >> g;
    int n = s.size();
    for (int i = 1, j = 0; i < n; ++i)
    {
        while (j && s[i] != s[j])
            j = f[j];
        if (s[i] == s[j])
            j++;
        f[i + 1] = j;
    }
    int t = f[n];
    while (2 * t + g > n)
        t = f[t];
    cout << t;
}
