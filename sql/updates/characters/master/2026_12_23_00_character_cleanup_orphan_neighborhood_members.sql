-- Remove orphan neighborhood members left behind after failed neighborhood creation
DELETE nm
FROM `neighborhood_members` nm
LEFT JOIN `neighborhoods` n ON n.`guid` = nm.`neighborhoodGuid`
WHERE n.`guid` IS NULL;
