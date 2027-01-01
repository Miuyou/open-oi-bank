#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct job
{
    int t, d;
} a[N];
bool cmp(job x, job y)
{
    return x.d < y.d;
}
priority_queue<int> q;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].t >> a[i].d;
    sort(a + 1, a + n + 1, cmp);
    long long sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        sum += a[i].t;
        q.push(a[i].t);
        if (sum > a[i].d)
        {
            sum -= q.top();
            q.pop();
        }
    }
    cout << q.size() << " " << sum;
}
