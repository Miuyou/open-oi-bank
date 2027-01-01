#include <bits/stdc++.h>
using namespace std;
const int N = 31;
int d, b[N][N], pos[N];
int process(string s, int id)
{
    int a[N], ans = 0;
    for (int i = 0; i < d; ++i)
        a[i] = s[i] - '0';
    for (int i = 0; i < d; ++i)
    {
        int v = a[i];
        if (!v)
            continue;
        if (!pos[i])
        {
            if (!id)
                return -1;
            pos[i] = id;
            for (int j = i; j < d; ++j)
                b[i][j] = a[j] * v % 3;
            return id;
        }
        ans = max(ans, pos[i]);
        for (int j = i; j < d; ++j)
            a[j] = (a[j] + 6 - v * b[i][j]) % 3;
    }
    return ans;
}
int main()
{
    int n, q;
    cin >> d >> n >> q;
    string s;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s;
        process(s, i);
    }
    while (q--)
    {
        cin >> s;
        cout << process(s, 0) << "\n";
    }
}
