#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;

vector<int> v[N];
int height(int x)
{
    int t = 0;
    for (int y : v[x])
        t = max(t, height(y));
    return t + 1;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        v[x].push_back(i);
    }
    int best = 0, cnt = 0;
    for (int x : v[0])
    {
        int t = height(x);
        if (t > best)
        {
            best = t;
            cnt = 0;
        }
        if (t == best)
            cnt++;
    }
    cout << best << " " << cnt;
}
