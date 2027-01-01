#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
int a[N], b[N];
bool used[N], keep[N];
int main()
{
    int n;
    cin >> n;
    keep[0] = true;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &b[i]);
        keep[b[i]] = true;
    }
    int p = 0, mex = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (b[i] > b[i - 1])
            a[i] = b[i - 1];
        else
        {
            while (p < n && keep[p])
                p++;
            if (p == n)
            {
                cout << -1;
                return 0;
            }
            a[i] = p++;
        }
        used[a[i]] = true;
        while (used[mex])
            mex++;
        if (mex != b[i])
        {
            cout << -1;
            return 0;
        }
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", a[i], i == n ? '\n' : ' ');
}
