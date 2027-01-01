#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int w[4], nxt[4];
long long f[N];
char s[N];
int main()
{
    cin >> (s + 1);
    for (int i = 0; i < 4; ++i)
        cin >> w[i];
    for (int i = strlen(s + 1); i >= 0; --i)
    {
        f[i] = 1LL << 60;
        for (int c = 0; c < 4; ++c)
        {
            if (i && s[i] == 'a' + c)
                continue;
            long long t = w[c];
            if (nxt[c])
                t += f[nxt[c]];
            f[i] = min(f[i], t);
        }
        if (i)
            nxt[s[i] - 'a'] = i;
    }
    cout << f[0];
}
