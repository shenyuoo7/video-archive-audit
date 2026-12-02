-- Run with the mysql client using --batch --skip-column-names.
-- The database's DATETIME values must correspond to this timezone.
SET time_zone = '+00:00';

-- Limit this query to a relevant monitor and date range in production.
SELECT MonitorId, Id,
       CAST(UNIX_TIMESTAMP(StartDateTime) * 1000 AS SIGNED),
       CAST(UNIX_TIMESTAMP(EndDateTime) * 1000 AS SIGNED)
FROM Events
WHERE StartDateTime IS NOT NULL
  AND EndDateTime > StartDateTime
ORDER BY MonitorId, StartDateTime, Id;
