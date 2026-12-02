# Event replay gap audit

ZoneMinder's event playback can open archived clips by event ID. This read-only
utility exports boundaries between adjacent clips on the same monitor where the
recorded event metadata leaves a gap above a configurable tolerance. Overlapping
event intervals are merged, so a nested clip cannot shorten known coverage.

From this directory, run:

    g++ -std=c++17 -Wall -Wextra -Werror event_gaps.cpp -o event_gaps
    mysql --batch --skip-column-names zoneminder < export_events.sql > events.tsv
    ./event_gaps 5000 < events.tsv
    python3 test.py

The client needs read permissions. Set the session timezone in the SQL to match
the stored timestamps and narrow the query to the review window if needed.
SQL exports closed intervals with positive duration; its DATETIME columns have
one-second resolution. Results contain the adjacent event IDs and the gap in
epoch milliseconds. The tool checks indexed coverage between closed events.
A motion-only monitor naturally has inactive periods; diagnosing camera
disconnections, frame drops inside files, or open events requires other evidence.
The host test uses synthetic data and does not connect to MySQL or play clips.
