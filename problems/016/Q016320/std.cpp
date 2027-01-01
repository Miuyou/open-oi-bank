#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct node
{
    int x, y, z;
    bool operator<(const node &b) const
    {
        if (x != b.x)
            return x < b.x;
        if (y != b.y)
            return y < b.y;
        return z < b.z;
    }
} p[N];
int main()
{
    int n;
    string s;
    cin >> n >> s;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> a;
        p[i] = p[i - 1];
        if (s[i - 1] == 'R')
        {
            ++p[i].x;
            ++p[i].y;
        }
        else if (s[i - 1] == 'G')
            --p[i].x;
        else
            --p[i].y;
        p[i].z += a;
    }
    sort(p, p + n + 1);
    long long ans = 0;
    for (int l = 0, r; l <= n; l = r)
    {
        long long sum = 0;
        r = l;
        while (r <= n && p[r].x == p[l].x && p[r].y == p[l].y)
        {
            ans += 1LL * (r - l) * p[r].z - sum;
            sum += p[r].z;
            ++r;
        }
    }
    cout << ans;
}
