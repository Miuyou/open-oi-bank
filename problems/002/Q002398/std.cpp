#include <bits/stdc++.h>
using namespace std;
const int N = 8010;
char s[N];
int f[N];
int main()
{
    int d;
    cin >> (s + 1) >> d;
    int n = strlen(s + 1);
    for (int i = 1; i <= n; ++i)
    {
        int pre = 0;
        for (int j = 1; j <= n; ++j)
        {
            int x = f[j];
            f[j] = max(f[j], f[j - 1]);
            if (s[i] == s[j] && abs(i - j) >= d)
                f[j] = max(f[j], pre + 1);
            pre = x;
        }
    }
    cout << f[n];
}
