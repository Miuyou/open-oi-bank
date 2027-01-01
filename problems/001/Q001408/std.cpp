#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
int a[N], d[N], b[30];
int main()
{
    int n, m = 1;
    long long sum = 0;
    cin >> n;
    b[1] = 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        if (i > 1 && a[i] < a[i - 1])
            b[++m] = i;
    }
    b[m + 1] = n + 1;
    for (int u = 1; u < m; ++u)
        for (int v = u + 1; v <= m; ++v)
        {
            int j = b[v];
            for (int i = b[u]; i < b[u + 1]; ++i)
            {
                while (j < b[v + 1] && a[j] < a[i])
                    j++;
                d[i] += j - b[v];
                sum += j - b[v];
            }
            int p = b[u];
            for (int i = b[v]; i < b[v + 1]; ++i)
            {
                while (p < b[u + 1] && a[p] <= a[i])
                    p++;
                d[i] += b[u + 1] - p;
            }
        }
    int id = 1;
    for (int i = 2; i <= n; ++i)
        if (d[i] > d[id])
            id = i;
    cout << sum - d[id] << " " << id;
}
