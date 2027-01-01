#include <bits/stdc++.h>
using namespace std;
const int N = 2500 + 10;
char a[N][N];
int p[N];
bool used[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    for (int i = 1; i <= k; ++i)
    {
        cin >> p[i];
        used[p[i]] = true;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (used[i])
            continue;
        int j = 1;
        while (j <= k && a[i][p[j]] == '0')
            ++j;
        for (int t = k; t >= j; --t)
            p[t + 1] = p[t];
        p[j] = i;
        ++k;
    }
    for (int i = 1; i <= n; ++i)
        cout << p[i] << (i == n ? '\n' : ' ');
}
