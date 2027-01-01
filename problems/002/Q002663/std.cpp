#include <bits/stdc++.h>
using namespace std;
const int N = 5000 + 10;
int x[N], y[N], c[N][2], cnt;
int insert(int p, int i)
{
    if (!p)
        return i;
    int d = x[i] > x[p];
    int q = insert(c[p][d], i);
    c[p][d] = q;
    if (y[q] > y[p])
        return p;
    c[p][d] = c[q][d ^ 1];
    c[q][d ^ 1] = p;
    cnt++;
    return q;
}
int main()
{
    int n, root = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> x[i] >> y[i];
        cnt = 0;
        root = insert(root, i);
        cout << x[root] << " " << cnt << "\n";
    }
}
