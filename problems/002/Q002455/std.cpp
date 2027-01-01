#include <bits/stdc++.h>
using namespace std;
vector<int> a[200005];

void query(const vector<int> &row, int p)
{
    int m = row.size();
    if (abs(p) > m)
        cout << "NONE\n";
    else
        cout << row[p > 0 ? p - 1 : m + p] << '\n';
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int m;
        cin >> m;
        a[i].resize(m);
        for (int &x : a[i])
            cin >> x;
    }
    while (q--)
    {
        int i, p;
        cin >> i >> p;
        query(a[i], p);
    }
}
