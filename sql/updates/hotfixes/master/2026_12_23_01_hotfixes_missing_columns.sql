SET NAMES utf8mb4;

ALTER TABLE `exterior_component`
  ADD COLUMN `PositionX` float NOT NULL DEFAULT '0',
  ADD COLUMN `PositionY` float NOT NULL DEFAULT '0',
  ADD COLUMN `PositionZ` float NOT NULL DEFAULT '0',
  ADD COLUMN `Field_7` tinyint unsigned NOT NULL DEFAULT '0',
  ADD COLUMN `Field_9` int NOT NULL DEFAULT '0',
  ADD COLUMN `Field_11` int NOT NULL DEFAULT '0';

ALTER TABLE `exterior_component_exit_point`
  ADD COLUMN `PositionX` float NOT NULL DEFAULT '0',
  ADD COLUMN `PositionY` float NOT NULL DEFAULT '0',
  ADD COLUMN `PositionZ` float NOT NULL DEFAULT '0',
  ADD COLUMN `RotationX` float NOT NULL DEFAULT '0',
  ADD COLUMN `RotationY` float NOT NULL DEFAULT '0',
  ADD COLUMN `RotationZ` float NOT NULL DEFAULT '0';

ALTER TABLE `exterior_component_group`
  ADD COLUMN `ExteriorComponentID` int unsigned NOT NULL DEFAULT '0',
  ADD COLUMN `PositionX` float NOT NULL DEFAULT '0',
  ADD COLUMN `PositionY` float NOT NULL DEFAULT '0',
  ADD COLUMN `PositionZ` float NOT NULL DEFAULT '0';

ALTER TABLE `exterior_component_hook`
  ADD COLUMN `PositionX` float NOT NULL DEFAULT '0',
  ADD COLUMN `PositionY` float NOT NULL DEFAULT '0',
  ADD COLUMN `PositionZ` float NOT NULL DEFAULT '0',
  ADD COLUMN `RotationX` float NOT NULL DEFAULT '0',
  ADD COLUMN `RotationY` float NOT NULL DEFAULT '0',
  ADD COLUMN `RotationZ` float NOT NULL DEFAULT '0',
  ADD COLUMN `ExteriorComponentTypeID` int NOT NULL DEFAULT '0';

ALTER TABLE `exterior_component_type`
  ADD COLUMN `Flags` int NOT NULL DEFAULT '0';

ALTER TABLE `house`
  ADD COLUMN `InternalName` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci,
  ADD COLUMN `HouseTypeID` int NOT NULL DEFAULT '0',
  ADD COLUMN `MapID` int NOT NULL DEFAULT '0',
  ADD COLUMN `Flags` int NOT NULL DEFAULT '0';

ALTER TABLE `room_component_option`
  ADD COLUMN `RoomComponentID` int NOT NULL DEFAULT '0',
  ADD COLUMN `HouseThemeID` int NOT NULL DEFAULT '0';

ALTER TABLE `room_component_option_texture`
  ADD COLUMN `Flags` int NOT NULL DEFAULT '0',
  ADD COLUMN `RoomComponentOptionID` int NOT NULL DEFAULT '0',
  ADD COLUMN `RoomComponentTextureID` int NOT NULL DEFAULT '0';

ALTER TABLE `room_component_texture`
  ADD COLUMN `FileDataID` int NOT NULL DEFAULT '0',
  ADD COLUMN `RoomComponentID` int unsigned NOT NULL DEFAULT '0',
  ADD COLUMN `Type` int NOT NULL DEFAULT '0',
  ADD COLUMN `UiOrder` int NOT NULL DEFAULT '0';

ALTER TABLE `room_grid_line`
  ADD COLUMN `OffsetX` float NOT NULL DEFAULT '0',
  ADD COLUMN `OffsetY` float NOT NULL DEFAULT '0',
  ADD COLUMN `OffsetZ` float NOT NULL DEFAULT '0',
  ADD COLUMN `SizeX` float NOT NULL DEFAULT '0',
  ADD COLUMN `SizeY` float NOT NULL DEFAULT '0',
  ADD COLUMN `RoomWmoDataID` int unsigned NOT NULL DEFAULT '0';

ALTER TABLE `room_wmo_data`
  ADD COLUMN `BoundingBoxMinX` float NOT NULL DEFAULT '0',
  ADD COLUMN `BoundingBoxMinY` float NOT NULL DEFAULT '0',
  ADD COLUMN `BoundingBoxMinZ` float NOT NULL DEFAULT '0',
  ADD COLUMN `BoundingBoxMaxX` float NOT NULL DEFAULT '0',
  ADD COLUMN `BoundingBoxMaxY` float NOT NULL DEFAULT '0',
  ADD COLUMN `BoundingBoxMaxZ` float NOT NULL DEFAULT '0';
