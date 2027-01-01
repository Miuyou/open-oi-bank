#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
char s[20005], t[505];
long long f[505];
int main()
{
    cin >> s >> (t + 1);
    int m = strlen(t + 1);
    f[0] = 1;
    for (int i = 0; s[i]; ++i)
    {
        for (int j = m; j >= 0; --j)
        {
            if (s[i] == '?')
                f[j] *= 3;
            if (j && (s[i] == '?' || s[i] == t[j]))
                f[j] += f[j - 1];
            f[j] %= mod;
        }
    }
    cout << f[m];
}
