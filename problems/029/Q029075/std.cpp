#include <bits/stdc++.h>
using namespace std;
struct Frame
{
    int d, id;
    bool operator<(const Frame &b) const
    {
        if (d != b.d)
            return d < b.d;
        return id > b.id;
    }
};
int main()
{
    int n, k, h;
    cin >> n >> k >> h;
    vector<Frame> p(2 * k);
    int m = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        p[m++] = {abs(x - h), i};
        if (m == 2 * k || i == n)
        {
            partial_sort(p.begin(), p.begin() + k, p.begin() + m);
            m = k;
        }
    }
    for (int i = 0; i < k; ++i)
        cout << p[i].id << (i + 1 == k ? '\n' : ' ');
}
