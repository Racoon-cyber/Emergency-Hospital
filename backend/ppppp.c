/* Emergency Hospital Management System - OS simulation in C
 * Patients = processes, hospital equipment = resources.
 * Scheduling : FCFS, SJF, SRTF, Priority (NP), Priority (P), Round Robin
 * Resources  : allocation, request tracking, Work/Finish deadlock detection
 * Graphs     : Resource Allocation Graph and Wait-For Graph (text form)
 * Recovery   : terminate victim or preempt its resources
 * Compile    : gcc emergency_hospital.c -o hospital        Run: ./hospital
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXP 20
#define NR 4
#define MAXG 2000
#define QMAX 20000
enum { FCFS, SJF, SRTF, PRI, PRIP, RR, NALG };

static const char *RN[NR] = {"ICU Bed", "Ventilator", "Op. Theatre", "Diagnostic"};
static const char *AB[NR] = {"ICU", "Vent", "OT", "Diag"};
static const char *AN[NALG] = {"FCFS", "SJF (non-preemptive)", "SRTF (preemptive SJF)",
                               "Priority (non-preemptive)", "Priority (preemptive)", 
                               "Round Robin"};
static const char *SH[NALG] = {"FCFS", "SJF", "SRTF", "Prio", "PrioP", "RR"};

typedef struct {
    char name[32], id[8];
    int at, bt, pr, need[NR], alloc[NR], req[NR];
    int rem, ct, tat, wt, rt, st; 
    /* st (deadlock table): 0 active, 1 terminated, 2 preempted */
} Pt;
typedef struct { int p, s, e; } Seg; /* p = -1 means idle */
typedef struct {
    Pt ps[MAXP]; Seg g[MAXG]; int ng, mk;
    double wt, tat, ct, rt, cpu, th, uw, ru[NR];
} Res;

static int tot[NR] = {2, 2, 1, 1};
static Pt P[MAXP], D[MAXP];
static int nP = 0, nD = 0, aff = 0, steps = 0, qd = 2, haveLast = 0, lastAlg = 0;
static Res last, allR[NALG];

/* ---------- input helpers ---------- */
static int ri(const char *m) {
    char b[64]; int v;
    printf("%s", m);
    while (1) {
        if (!fgets(b, sizeof b, stdin)) exit(0);
        if (sscanf(b, "%d", &v) == 1) return v;
        printf("Please enter a number: ");
    }
}
static void rs(const char *m, char *o, int n) {
    printf("%s", m);
    if (!fgets(o, n, stdin)) exit(0);
    o[strcspn(o, "\n")] = 0;
}
static int eq(double a, double b) { return a - b < 0.005 && b - a < 0.005; }

/* ---------- patient data ---------- */
static void mkp(Pt *p, const char *nm, const char *id, int at, int bt, int pr, int a, 
    int b, int c, int d) {
    memset(p, 0, sizeof *p);
    strncpy(p->name, nm, 31); strncpy(p->id, id, 7);
    p->at = at; p->bt = bt; p->pr = pr;
    p->need[0] = a; p->need[1] = b; p->need[2] = c; p->need[3] = d;
}
static void sample(void) {
    nP = 5;
    mkp(&P[0], "Arjun Kumar", "P1", 0, 8, 3, 1, 1, 0, 0);
    mkp(&P[1], "Meena Iyer", "P2", 1, 4, 1, 1, 1, 0, 1);
    mkp(&P[2], "Rahul Nair", "P3", 2, 9, 4, 0, 0, 1, 0);
    mkp(&P[3], "Sara Khan", "P4", 3, 5, 2, 1, 0, 1, 1);
    mkp(&P[4], "Divya Rao", "P5", 4, 2, 1, 0, 1, 0, 1);
    puts("Sample patients loaded.");
}
static void addPatient(void) {
    char nm[32], id[8]; int k, at, bt, pr, nd[NR];
    if (nP >= MAXP) { puts("Patient table full."); return; }
    rs("Patient name: ", nm, 32);
    snprintf(id, sizeof id, "P%d", (nP + 1) % 100);
    at = ri("Arrival time: "); bt = ri("Burst (treatment) time: "); 
    pr = ri("Priority (1 = most urgent): ");
    for (k = 0; k < NR; k++) { printf("Units of %s needed: ", RN[k]); nd[k] = ri(""); }
    mkp(&P[nP], nm, id, at, bt < 1 ? 1 : bt, pr, nd[0], nd[1], nd[2], nd[3]);
    nP++;
}
static void showP(void) {
    int i, k;
    printf("\n%-14s %-4s %3s %3s %3s ", "Patient", "PID", "AT", "BT", "PR");
    for (k = 0; k < NR; k++) printf("%-5s ", AB[k]);
    puts("");
    for (i = 0; i < nP; i++) {
        printf("%-14s %-4s %3d %3d %3d ", P[i].name, P[i].id, P[i].at, P[i].bt, P[i].pr);
        for (k = 0; k < NR; k++) printf("%-5d ", P[i].need[k]);
        puts("");
    }
    printf("Resource totals: ");
    for (k = 0; k < NR; k++) printf("%s=%d  ", RN[k], tot[k]);
    puts("");
}

/* ---------- CPU scheduling ---------- */
static void addseg(Res *R, int p, int s, int e) {
    if (R->ng && R->g[R->ng - 1].p == p && R->g[R->ng - 1].e == s) { R->g[R->ng - 1].e = e; 
        return; }
    if (R->ng < MAXG) { R->g[R->ng].p = p; R->g[R->ng].s = s; R->g[R->ng].e = e; R->ng++; }
}
static void radd(Pt *ps, int n, int t, int *Q, int *qt, int *inq) {
    for (;;) {
        int b = -1, i;
        for (i = 0; i < n; i++) if (!inq[i] && ps[i].at <= t && (b < 0 || ps[i].at < ps[b].at)) b = i;
        if (b < 0) return;
        Q[(*qt)++] = b; inq[b] = 1;
    }
}
static void sched(int alg, int q, Res *R) {
    static int Q[QMAX];
    int n = nP, t = 0, d = 0, i, k, qh = 0, qt = 0, inq[MAXP] = {0};
    memset(R, 0, sizeof *R);
    Pt *ps = R->ps;
    for (i = 0; i < n; i++) {
        ps[i] = P[i]; if (ps[i].bt < 1) ps[i].bt = 1;
        ps[i].rem = ps[i].bt; ps[i].ct = -1; ps[i].rt = -1;
    }
    if (alg != RR) {
        while (d < n) {
            int b = -1, run, nx = 1 << 30;
            for (i = 0; i < n; i++) {
                if (ps[i].ct >= 0 || ps[i].at > t) continue;
                if (b < 0) { b = i; continue; }
                int better;
                switch (alg) {
                    case FCFS: better = ps[i].at < ps[b].at; 
                        break;
                    case SJF:  better = ps[i].bt < ps[b].bt || 
                        (ps[i].bt == ps[b].bt && ps[i].at < ps[b].at); 
                        break;
                    case SRTF: better = ps[i].rem < ps[b].rem || 
                        (ps[i].rem == ps[b].rem && ps[i].at < ps[b].at); 
                        break;
                    default:   better = ps[i].pr < ps[b].pr || 
                        (ps[i].pr == ps[b].pr && ps[i].at < ps[b].at);
                }
                if (better) b = i;
            }
            if (b < 0) { /* CPU idle until next arrival */
                for (i = 0; i < n; i++) if (ps[i].ct < 0 && ps[i].at < nx) nx = ps[i].at;
                addseg(R, -1, t, nx); t = nx; continue;
            }
            if (ps[b].rt < 0) ps[b].rt = t - ps[b].at;
            run = ps[b].rem;
            if (alg == SRTF || alg == PRIP) { 
                /* preemptive: run only until the next arrival */
                for (i = 0; i < n; i++) 
                if (ps[i].ct < 0 && ps[i].at > t && ps[i].at < nx) nx = ps[i].at;
                if (nx - t < run) run = nx - t;
            }
            addseg(R, b, t, t + run); t += run; ps[b].rem -= run;
            if (ps[b].rem == 0) { ps[b].ct = t; d++; }
        }
    } else {
        while (d < n) {
            int b, r, nx = 1 << 30;
            radd(ps, n, t, Q, &qt, inq);
            if (qh == qt) {
                for (i = 0; i < n; i++) if (!inq[i] && ps[i].at < nx) nx = ps[i].at;
                addseg(R, -1, t, nx); t = nx; continue;
            }
            b = Q[qh++];
            if (ps[b].rt < 0) ps[b].rt = t - ps[b].at;
            r = ps[b].rem < q ? ps[b].rem : q;
            addseg(R, b, t, t + r); t += r; ps[b].rem -= r;
            radd(ps, n, t, Q, &qt, inq);
            if (ps[b].rem > 0) Q[qt++] = b; else { ps[b].ct = t; d++; }
        }
    }
    {
        double sw = 0, stt = 0, sc = 0, sr = 0, uw = 0; int busy = 0, urg = ps[0].pr, cu = 0;
        for (i = 0; i < n; i++) if (ps[i].pr < urg) urg = ps[i].pr;
        for (i = 0; i < n; i++) {
            ps[i].tat = ps[i].ct - ps[i].at; ps[i].wt = ps[i].tat - ps[i].bt;
            sw += ps[i].wt; stt += ps[i].tat; sc += ps[i].ct; sr += ps[i].rt; busy += ps[i].bt;
            if (ps[i].ct > R->mk) R->mk = ps[i].ct;
            if (ps[i].pr == urg) { uw += ps[i].wt; cu++; }
        }
        R->wt = sw / n; R->tat = stt / n; R->ct = sc / n; R->rt = sr / n;
        R->cpu = 100.0 * busy / R->mk; R->th = (double)n / R->mk; R->uw = uw / cu;
        for (k = 0; k < NR; k++) {
            double s = 0;
            for (i = 0; i < n; i++) s += (double)ps[i].bt * ps[i].need[k];
            R->ru[k] = tot[k] ? 100.0 * s / ((double)tot[k] * R->mk) : 0;
        }
    }
}
static void printRes(Res *R, int alg) {
    int i, k;
    printf("\n=== %s", AN[alg]);
    if (alg == RR) printf(" (q=%d)", qd);
    printf(" ===\nGantt chart:\n%d", R->g[0].s);
    for (i = 0; i < R->ng; i++) {
        printf(" |%s| %d", R->g[i].p < 0 ? "idle" : R->ps[R->g[i].p].id, R->g[i].e);
    }
    printf("\n\n%-14s %-4s %3s %3s %3s %5s %5s %5s %5s\n", "Patient", "PID", "AT", "BT", 
        "PR", "CT", "TAT", "WT", "RT");
    for (i = 0; i < nP; i++) {
        Pt *p = &R->ps[i];
        printf("%-14s %-4s %3d %3d %3d %5d %5d %5d %5d\n", p->name, p->id, p->at, p->bt,
             p->pr, p->ct, p->tat, p->wt, p->rt);
        for (k = 0; k < NR; k++) if (p->need[k] > tot[k]) { printf("  warning: %s needs more %s
             than the hospital owns\n", p->id, RN[k]); break; }
    }
    printf("\nAvg waiting %.2f | Avg turnaround %.2f | Avg completion %.2f | 
        Avg response %.2f\n", R->wt, R->tat, R->ct, R->rt);
    printf("Treatment-staff utilization %.2f%% | Throughput %.3f patients/unit | 
        Makespan %d\n", R->cpu, R->th, R->mk);
    for (k = 0; k < NR; k++) printf("%s utilization %.2f%%\n", RN[k], R->ru[k]);
}
static void runSched(void) {
    int a, i;
    if (!nP) { puts("Add patients first."); return; }
    puts("\nAlgorithms:");
    for (i = 0; i < NALG; i++) printf("  %d. %s\n", i + 1, AN[i]);
    a = ri("Choose: ") - 1;
    if (a < 0 || a >= NALG) { puts("Invalid choice."); return; }
    if (a == RR) { qd = ri("Time quantum: "); if (qd < 1) qd = 1; } 
    /* quantum only for Round Robin */
    sched(a, qd, &last); lastAlg = a; haveLast = 1; printRes(&last, a);
}
static void stateAt(void) {
    int t, i, k, run = -1, al[NR] = {0};
    if (!haveLast) { puts("Run a scheduling algorithm first (option 5)."); return; }
    t = ri("Time t: ");
    for (i = 0; i < last.ng; i++) if (last.g[i].p >= 0 && last.g[i].s <= t && t < last.g[i].e)
     run = last.g[i].p;
    printf("\nProcess states at t=%d (%s)\n", t, AN[lastAlg]);
    for (i = 0; i < nP; i++) {
        Pt *p = &last.ps[i];
        printf("  %-14s %-4s %s\n", p->name, p->id, p->at > t ? "New" : i == run ? 
            "Running" : p->ct <= t ? "Terminated" : "Ready (in ready queue)");
    }
    if (run >= 0) for (k = 0; k < NR; k++) al[k] = last.ps[run].need[k];
    printf("Resources:\n");
    for (k = 0; k < NR; k++) printf("  %-12s total %d  allocated %d  available %d\n",
         RN[k], tot[k], al[k], tot[k] - al[k]);
}

/* ---------- deadlock detection, graphs, recovery ---------- */
static int detect(int *fin, int *av) {
    int w[NR], i, k, ch = 1, cnt = 0;
    for (k = 0; k < NR; k++) {
        av[k] = tot[k];
        for (i = 0; i < nD; i++) if (D[i].st != 1) av[k] -= D[i].alloc[k];
        w[k] = av[k];
    }
    for (i = 0; i < nD; i++) {
        int z = 1;
        for (k = 0; k < NR; k++) if (D[i].alloc[k]) z = 0;
        fin[i] = D[i].st == 1 || z;
    }
    while (ch) {
        ch = 0;
        for (i = 0; i < nD; i++) {
            int ok = 1;
            if (fin[i]) continue;
            for (k = 0; k < NR; k++) if (D[i].req[k] > w[k]) ok = 0;
            if (ok) { for (k = 0; k < NR; k++) w[k] += D[i].alloc[k]; fin[i] = 1; ch = 1; }
        }
    }
    for (i = 0; i < nD; i++) if (!fin[i]) cnt++;
    if (cnt > aff) aff = cnt;
    return cnt;
}
static void mkd(Pt *p, const char *nm, const char *id, int pr, const int *a, const int *r) {
    memset(p, 0, sizeof *p);
    strncpy(p->name, nm, 31); strncpy(p->id, id, 7); p->pr = pr;
    memcpy(p->alloc, a, sizeof p->alloc); memcpy(p->req, r, sizeof p->req);
}
static void scenario(void) {
    int t0[NR] = {2, 2, 1, 1}; memcpy(tot, t0, sizeof tot);
    nD = 4; aff = 0; steps = 0;
    mkd(&D[0], "Arjun Kumar", "P1", 3, (int[]){1, 1, 0, 0}, (int[]){0, 1, 0, 0});
    mkd(&D[1], "Meena Iyer", "P2", 1, (int[]){1, 1, 0, 0}, (int[]){1, 0, 0, 0});
    mkd(&D[2], "Rahul Nair", "P3", 2, (int[]){0, 0, 1, 0}, (int[]){0, 0, 0, 1});
    mkd(&D[3], "Sara Khan", "P4", 2, (int[]){0, 0, 0, 1}, (int[]){0, 0, 0, 0});
    puts("Scenario loaded: P1 and P2 each hold 1 ICU bed + 
        1 ventilator and each waits for the unit the other holds.");
}
static void addRow(void) {
    char nm[32], id[8]; int k, a[NR], r[NR], pr;
    if (nD >= MAXP) { puts("Table full."); return; }
    rs("Patient name: ", nm, 32); snprintf(id, sizeof id, "P%d", (nD + 1) % 100);
    pr = ri("Priority (1 = most urgent): ");
    for (k = 0; k < NR; k++) { printf("Allocation of %s: ", RN[k]); a[k] = ri(""); }
    for (k = 0; k < NR; k++) { printf("Request for %s: ", RN[k]); r[k] = ri(""); }
    mkd(&D[nD++], nm, id, pr, a, r);
}
static void showD(void) {
    int fin[MAXP], av[NR], i, k, cnt;
    if (!nD) { puts("Deadlock table is empty. Load the scenario (option 8)."); return; }
    cnt = detect(fin, av);
    printf("\n%-12s %-3s %-2s |", "Patient", "PID", "PR");
    for (k = 0; k < NR; k++) printf(" A:%-4s", AB[k]);
    printf(" |");
    for (k = 0; k < NR; k++) printf(" R:%-4s", AB[k]);
    printf(" | State\n");
    for (i = 0; i < nD; i++) {
        printf("%-12s %-3s %-2d |", D[i].name, D[i].id, D[i].pr);
        for (k = 0; k < NR; k++) printf(" %-6d", D[i].alloc[k]);
        printf(" |");
        for (k = 0; k < NR; k++) printf(" %-6d", D[i].req[k]);
        printf(" | %s\n", D[i].st == 1 ? "Terminated" : !fin[i] ? "DEADLOCKED" : D[i].st == 2 ? "Preempted (Ready)" : "Can finish");
    }
    printf("Available: ");
    for (k = 0; k < NR; k++) printf("%s=%d  ", RN[k], av[k]);
    printf("\nDeadlock status: %s", cnt ? "DEADLOCK DETECTED - " : "No deadlock (safe)\n");
    if (cnt) { for (i = 0; i < nD; i++) if (!fin[i]) printf("%s ", D[i].id); puts(""); }
}
static int adjm[MAXP][MAXP], vis[MAXP], path[MAXP + 1], cyc[MAXP + 2], cl;
static int dfs(int u, int len) {
    int i, v;
    for (i = 0; i < len; i++) if (path[i] == u) { cl = 0; for (; i < len; i++) 
        cyc[cl++] = path[i]; cyc[cl++] = u; return 1; }
    if (vis[u]) return 0;
    vis[u] = 1; path[len] = u;
    for (v = 0; v < nD; v++) if (adjm[u][v] && dfs(v, len + 1)) return 1;
    return 0;
}
static void graphs(void) {
    int fin[MAXP], av[NR], i, j, k, cnt, any = 0;
    if (!nD) { puts("Deadlock table is empty. Load the scenario (option 8)."); return; }
    cnt = detect(fin, av);
    puts("\n--- Resource Allocation Graph (RAG) ---");
    puts("Allocation edge: [Resource] ==units==> (Patient)    Request edge: (Patient) 
        --units--> [Resource]");
    for (i = 0; i < nD; i++) if (D[i].st != 1) for (k = 0; k < NR; k++) {
        if (D[i].alloc[k]) printf("  [%s] ==%d==> (%s)\n", RN[k], D[i].alloc[k], D[i].id);
        if (D[i].req[k])   printf("  (%s) --%d--> [%s]\n", D[i].id, D[i].req[k], RN[k]);
    }
    puts("\n--- Wait-For Graph (WFG): Pi -> Pj means Pi waits for a resource held by Pj ---");
    memset(adjm, 0, sizeof adjm); memset(vis, 0, sizeof vis);
    for (i = 0; i < nD; i++) for (j = 0; j < nD; j++) {
        char b[64] = ""; int f = 0;
        if (i == j || D[i].st == 1 || D[j].st == 1) continue;
        for (k = 0; k < NR; k++) if (D[i].req[k] > av[k] && D[j].alloc[k] > 0) 
        { strcat(b, f ? "+" : ""); strcat(b, AB[k]); f = 1; }
        if (f) { adjm[i][j] = 1; any = 1; printf("  %s -> %s  
            (%s)%s\n", D[i].id, D[j].id, b, (!fin[i] && !fin[j]) ? "   <-- in deadlock" : ""); }
    }
    if (!any) puts("  (no wait-for edges)");
    for (i = 0; i < nD; i++) if (dfs(i, 0)) break;
    if (cnt && cl) { printf("Cycle: "); for (i = 0; i < cl; i++) printf("%s%s", 
        D[cyc[i]].id, i < cl - 1 ? " -> " : "\n"); }
    else if (cnt) puts("Deadlocked set found by Work/Finish algorithm.");
    else puts("No cycle: no deadlock.");
}
static void recover(void) {
    int fin[MAXP], av[NR], i, k, v = -1, byPrio, term, cnt;
    cnt = detect(fin, av);
    if (!cnt) { puts("No deadlock present, nothing to recover."); return; }
    byPrio = ri("Victim: 1 = lowest priority (least urgent), 
        2 = holds fewest resources: ") == 1;
    term = ri("Action: 1 = terminate victim, 
        2 = preempt its resources (victim restarts): ") == 1;
    for (i = 0; i < nD; i++) {
        int s1 = 0, s2 = 0;
        if (fin[i]) continue;
        if (v < 0) { v = i; continue; }
        for (k = 0; k < NR; k++) { s1 += D[i].alloc[k]; s2 += D[v].alloc[k]; }
        if (byPrio ? D[i].pr > D[v].pr : s1 < s2) v = i;
    }
    printf("Recovery %d: victim %s (%s, priority %d). ", ++steps, D[v].id, 
        D[v].name, D[v].pr);
    if (term) { for (k = 0; k < NR; k++) D[v].alloc[k] = D[v].req[k] = 0; 
        D[v].st = 1; puts("Terminated, resources released."); }
    else { for (k = 0; k < NR; k++) { D[v].req[k] += D[v].alloc[k]; 
        D[v].alloc[k] = 0; } D[v].st = 2; puts("Resources preempted; patient 
            returns to Ready and must re-request them."); }
    cnt = detect(fin, av);
    puts(cnt ? "Still deadlocked. Run another recovery step." : "Deadlock resolved:
         all remaining patients can now finish.");
}

/* ---------- performance analysis ---------- */
static void perf(void) {
    double M[8][NALG], B[8]; int mn[8] = {1, 1, 1, 1, 0, 0, 1, 1}, a, i, j, k, 
    fin[MAXP], av[NR], term = 0, urg;
    const char *H[8] = {"AvgWT", "AvgTAT", "AvgCT", "AvgRT", "Thruput", "Staff%", 
        "UrgentWT", "Makespan"};
    if (!nP) { puts("Add patients first."); return; }
    urg = P[0].pr; for (i = 0; i < nP; i++) if (P[i].pr < urg) urg = P[i].pr;
    for (a = 0; a < NALG; a++) {
        sched(a, qd, &allR[a]);
        M[0][a] = allR[a].wt; M[1][a] = allR[a].tat; M[2][a] = allR[a].ct; 
        M[3][a] = allR[a].rt;
        M[4][a] = allR[a].th; M[5][a] = allR[a].cpu; M[6][a] = allR[a].uw;
        M[7][a] = allR[a].mk;
    }
    for (j = 0; j < 8; j++) { B[j] = M[j][0]; for (a = 1; a < NALG; a++) 
        if (mn[j] ? M[j][a] < B[j] : M[j][a] > B[j]) B[j] = M[j][a]; }
    printf("\n=== PERFORMANCE ANALYSIS (RR q=%d, '*' marks best; UrgentWT = 
        avg wait of priority-%d patients) ===\n", qd, urg);
    printf("%-26s", "Algorithm");
    for (j = 0; j < 8; j++) printf(" %9s", H[j]);
    puts("");
    for (a = 0; a < NALG; a++) {
        printf("%-26s", AN[a]);
        for (j = 0; j < 8; j++) printf(" %8.2f%c", M[j][a], eq(M[j][a], B[j]) ? '*' : ' ');
        puts("");
    }
    printf("\nWaiting time per patient:\n%-22s %2s", "Patient", "PR");
    for (a = 0; a < NALG; a++) printf(" %6s", SH[a]);
    puts("");
    for (i = 0; i < nP; i++) {
        int m = allR[0].ps[i].wt;
        for (a = 1; a < NALG; a++) if (allR[a].ps[i].wt < m) m = allR[a].ps[i].wt;
        printf("%-14s (%-4s) %2d", P[i].name, P[i].id, P[i].pr);
        for (a = 0; a < NALG; a++) printf(" %5d%c", allR[a].ps[i].wt, 
            allR[a].ps[i].wt == m ? '*' : ' ');
        puts("");
    }
    printf("\nResource utilization (%%):\n%-14s %5s", "Resource", "Total");
    for (a = 0; a < NALG; a++) printf(" %6s", SH[a]);
    puts("");
    for (k = 0; k < NR; k++) {
        printf("%-14s %5d", RN[k], tot[k]);
        for (a = 0; a < NALG; a++) printf(" %6.1f", allR[a].ru[k]);
        puts("");
    }
    printf("\nDeadlock impact: ");
    if (!nD) puts("no data (load the scenario in option 8).");
    else {
        int cnt = detect(fin, av);
        for (i = 0; i < nD; i++) if (D[i].st == 1) term++;
        printf("%d patients in table, max affected %d (%.1f%%), recovery actions %d, 
            terminated %d, status %s.\n",
               nD, aff, 100.0 * aff / nD, steps, term, cnt ? "DEADLOCKED" : "safe");
    }
    puts("\nFindings:");
    for (j = 0; j < 4; j++) {
        const char *lbl[4] = {"Lowest average waiting time",
             "Lowest average turnaround time", "Lowest average completion time", 
             "Best average response time"};
        printf("  %s: ", lbl[j]);
        for (a = 0; a < NALG; a++) if (eq(M[j][a], B[j])) printf("%s ", SH[a]);
        printf("(%.2f)\n", B[j]);
    }
    printf("  Most urgent patients wait least under: ");
    for (a = 0; a < NALG; a++) if (eq(M[6][a], B[6])) printf("%s ", SH[a]);
    printf("(%.2f)\n", B[6]);
    puts("  Trade-offs: SJF/SRTF minimise average waiting; 
        Priority favours urgent cases but can starve the least urgent;");
    puts("  Round Robin improves response time at the cost of longer turnaround.");
}

/* ---------- menu ---------- */
int main(void) {
    int c, k;
    sample();
    for (;;) {
        puts("\n===== EMERGENCY HOSPITAL MANAGEMENT SYSTEM =====");
        puts(" 1 Add patient              2 Load sample patients     
             3 Show patients");
        puts(" 4 Set resource totals      5 Run scheduling            
            6 States/resources at time t");
        puts(" 7 Compare all + performance analysis");
        puts(" 8 Load deadlock scenario   9 Add deadlock-table row   
            10 Show table + detect deadlock");
        puts("11 Show RAG and Wait-For graph                         
            12 Recover one step");
        puts(" 0 Exit");
        c = ri("Choice: ");
        switch (c) {
            case 1: addPatient(); break;
            case 2: sample(); break;
            case 3: showP(); break;
            case 4: for (k = 0; k < NR; k++) { printf("Total %s: ", RN[k]); tot[k] = ri(""); 
                if (tot[k] < 1) tot[k] = 1; } break;
            case 5: runSched(); break;
            case 6: stateAt(); break;
            case 7: perf(); break;
            case 8: scenario(); break;
            case 9: addRow(); break;
            case 10: showD(); break;
            case 11: graphs(); break;
            case 12: recover(); break;
            case 0: return 0;
            default: puts("Invalid choice.");
        }
    }
}