#include <bits/stdc++.h>
using namespace std;
struct point
{
    long long x, y;
};
long long dis(point a, point b)
{
    long long x = a.x - b.x, y = a.y - b.y;
    return x * x + y * y;
}
struct node
{
    array<long long, 3> key;
    long long x, y;
    bool operator<(const node &b) const
    {
        return key < b.key;
    }
};
point p[705];
vector<node> a;
int main()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
    {
        cin >> p[i].x >> p[i].y;
        for (int j = 0; j < i; ++j)
        {
            long long x = p[i].x + p[j].x, y = p[i].y + p[j].y;
            a.push_back({{x, y, dis(p[i], p[j])}, p[i].x - p[j].x, p[i].y - p[j].y});
        }
    }
    sort(a.begin(), a.end());
    long long ans = 0;
    for (int l = 0, r; l < (int)a.size(); l = r)
    {
        r = l;
        while (r < (int)a.size() && a[r].key == a[l].key)
        {
            for (int i = l; i < r; ++i)
                ans = max(ans, abs(a[i].x * a[r].y - a[i].y * a[r].x) / 2);
            ++r;
        }
    }
    cout << ans;
}
