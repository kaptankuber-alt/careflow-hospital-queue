# CareFlow — Hospital Patient Queue Management

A polished, browser-based queue operations demo built around the original academic concept: **three linked-list FIFO priority queues plus one regular FIFO queue** in the C implementation, and the same priority-first service policy in the browser demo.

## What changed in this version

- Operations dashboard with live waiting, priority, served-today and longest-wait metrics.
- Patient intake with department, priority, reference and short operational note fields.
- Live queue table with search, priority filter and service/arrival sorting.
- Priority-first service: critical → serious → urgent → regular; FIFO within each lane.
- Edit and remove waiting tickets; undo the most recent serve action.
- Activity feed, sample-data loader, CSV export, clear/reset controls.
- Browser persistence using `localStorage`; data remains in the same browser on the same device.
- Responsive layout for desktop, tablet and mobile; keyboard-friendly native controls.
- Original C linked-list queue program retained as the terminal implementation.

## Run the web demo

No build step or dependencies are required. Open `index.html` in a modern browser, or publish the folder with GitHub Pages / Netlify.

## Compile the C program

```bash
gcc -Wall -Wextra -Wpedantic -std=c99 main.c -o careflow
./careflow
```

On Windows with MinGW:

```bash
gcc -Wall -Wextra -Wpedantic -std=c99 main.c -o careflow.exe
careflow.exe
```

## Data structure design

| Queue | Purpose | Enqueue | Dequeue |
|---|---|---:|---:|
| Priority level 1 | Critical | O(1) | O(1) |
| Priority level 2 | Serious | O(1) | O(1) |
| Priority level 3 | Urgent | O(1) | O(1) |
| Regular | Standard arrivals | O(1) | O(1) |

The browser demo uses arrays to keep the page dependency-free. The C program demonstrates linked-list queue nodes and explicit memory management. The service policy checks priority lanes in order and then the regular queue.

## Important limitations

- This is an **academic/demo project**, not a clinical system. Do not use it to make triage decisions or manage real patients.
- Use fictional names and data only. There is no authentication, role-based access, encryption, server database, audit-grade logging, backup service or multi-user synchronization.
- Browser data is stored locally and can be lost if site data is cleared or the browser/device is changed. Use CSV export for a simple backup.
- Strict priority can starve regular patients during sustained priority arrivals. A production design would need a clinically approved policy, fairness controls, access controls, secure server-side storage, audit trails and professional review.
- The longest-wait figure is a queue metric only; it is not a medical urgency indicator.

## Suggested GitHub description

CareFlow is a responsive hospital queue-management academic project demonstrating FIFO linked-list queues and priority-based service, with a browser dashboard, local persistence, ticket controls and CSV export.
