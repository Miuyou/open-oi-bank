#include <bits/stdc++.h>
using namespace std;
struct num
{
    long long x, y;
};
int t;
bool dfs(num a[], int n)
{
    if (n == 1)
        return a[0].x == t * a[0].y;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
        {
            num b[4], u = a[i], v = a[j];
            int k = 0;
            for (int p = 0; p < n; ++p)
                if (p != i && p != j)
                    b[k++] = a[p];
            long long x = u.x * v.y, y = u.y * v.x, z = u.y * v.y, w = u.x * v.x;
            num c[] = {{x + y, z}, {x - y, z}, {y - x, z}, {w, z}, {x, y}, {y, x}};
            for (auto r : c)
            {
                if (!r.y)
                    continue;
                b[k] = r;
                if (dfs(b, n - 1))
                    return true;
            }
        }
    return false;
}
int main()
{
    num a[4];
    for (auto &u : a)
        cin >> u.x, u.y = 1;
    cin >> t;
    cout << (dfs(a, 4) ? "YES" : "NO");
}
