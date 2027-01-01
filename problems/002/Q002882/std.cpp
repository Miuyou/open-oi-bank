#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int f[N];
string s;
int main()
{
    cin >> s;
    int n = s.size();
    for (int i = 1, j = 0; i < n; ++i)
    {
        while (j && s[j] != s[i])
            j = f[j];
        if (s[j] == s[i])
            j++;
        f[i + 1] = j;
    }
    int ans = n;
    for (int i = f[n]; i; i = f[i])
    {
        int p = n - i;
        ans = min(ans, (p - n % p) % p);
    }
    cout << ans;
}
