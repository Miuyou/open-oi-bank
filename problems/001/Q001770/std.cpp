#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pli = pair<ll, int>;
const int N = 100000 + 10;
int a[50], p[50];
ll s[N];
priority_queue<pli, vector<pli>, greater<pli>> q;
int main()
{
    int n, k, cnt = 0;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        q.push({a[i], i});
    }
    for (int j = 1; j <= k; ++j)
    {
        s[j] = q.top().first;
        cnt = 0;
        while (q.top().first == s[j])
        {
            int i = q.top().second;
            q.pop();
            cnt++;
            p[i]++;
            q.push({s[p[i]] + a[i], i});
        }
    }
    cout << s[k] << " " << cnt;
}
