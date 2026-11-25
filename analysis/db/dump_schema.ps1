# Dump the object definitions, column schemas, keys and row counts of AchievementDB (READ-ONLY)
# into analysis\db\.  Metadata queries only: no table data is read, nothing is written to the server.
$out = "C:\serverside_re\achievement\analysis\db"
New-Item -ItemType Directory -Force -Path "$out\procs" | Out-Null
$cn = New-Object System.Data.SqlClient.SqlConnection("Server=localhost\SQLEXPRESS;Database=AchievementDB;Integrated Security=True;TrustServerCertificate=True")
$cn.Open()

function Read-Rows($sql) {
    $c = $cn.CreateCommand(); $c.CommandText = $sql
    $r = $c.ExecuteReader(); $rows = @()
    while ($r.Read()) { $vals = @(); for ($i = 0; $i -lt $r.FieldCount; $i++) { $vals += [string]$r.GetValue($i) }; $rows += ,($vals -join '|') }
    $r.Close(); return ,$rows
}

# ---- stored procedures / views / functions: full text ------------------------------------------------
$names = Read-Rows "SELECT s.name + '.' + o.name FROM sys.objects o JOIN sys.schemas s ON s.schema_id = o.schema_id WHERE o.type IN ('P','V','TF','FN') ORDER BY o.type, o.name"
$defCmd = $cn.CreateCommand()
$defCmd.CommandText = "SELECT OBJECT_DEFINITION(OBJECT_ID(@n))"
$p = $defCmd.Parameters.Add("@n", [System.Data.SqlDbType]::NVarChar, 400)
foreach ($n in $names) {
    $p.Value = $n
    $def = $defCmd.ExecuteScalar()
    $file = Join-Path "$out\procs" (($n -replace '[^\w.-]', '_') + '.sql')
    [IO.File]::WriteAllText($file, [string]$def, [Text.Encoding]::UTF8)
}

# ---- all objects (tables included) ---------------------------------------------------------------------
[IO.File]::WriteAllLines("$out\objects.txt", (Read-Rows "SELECT o.type_desc, s.name + '.' + o.name, o.create_date, o.modify_date FROM sys.objects o JOIN sys.schemas s ON s.schema_id = o.schema_id WHERE o.type IN ('U','P','V','TF','FN','PK','UQ','F','C') ORDER BY o.type, o.name"), [Text.Encoding]::UTF8)

# ---- columns with types, defaults, identity -----------------------------------------------------------
[IO.File]::WriteAllLines("$out\columns.txt", (@("tbl|column_id|col|type|max_length|precision|scale|is_nullable|is_identity|default") + (Read-Rows "SELECT t.name, c.column_id, c.name, ty.name, c.max_length, c.precision, c.scale, c.is_nullable, c.is_identity, ISNULL(dc.definition, '') FROM sys.columns c JOIN sys.tables t ON t.object_id = c.object_id JOIN sys.types ty ON ty.user_type_id = c.user_type_id LEFT JOIN sys.default_constraints dc ON dc.parent_object_id = c.object_id AND dc.parent_column_id = c.column_id ORDER BY t.name, c.column_id")), [Text.Encoding]::UTF8)

# ---- primary keys / unique indexes / foreign keys -------------------------------------------------------
[IO.File]::WriteAllLines("$out\keys.txt", (@("tbl|idx|is_pk|is_unique|key_ordinal|col") + (Read-Rows "SELECT t.name, i.name, i.is_primary_key, i.is_unique, ic.key_ordinal, c.name FROM sys.indexes i JOIN sys.tables t ON t.object_id = i.object_id JOIN sys.index_columns ic ON ic.object_id = i.object_id AND ic.index_id = i.index_id JOIN sys.columns c ON c.object_id = ic.object_id AND c.column_id = ic.column_id WHERE i.is_primary_key = 1 OR i.is_unique = 1 ORDER BY t.name, i.name, ic.key_ordinal")), [Text.Encoding]::UTF8)
[IO.File]::WriteAllLines("$out\foreignkeys.txt", (Read-Rows "SELECT OBJECT_NAME(fk.parent_object_id), fk.name, OBJECT_NAME(fk.referenced_object_id), COL_NAME(fkc.parent_object_id, fkc.parent_column_id), COL_NAME(fkc.referenced_object_id, fkc.referenced_column_id) FROM sys.foreign_keys fk JOIN sys.foreign_key_columns fkc ON fkc.constraint_object_id = fk.object_id ORDER BY 1, 2"), [Text.Encoding]::UTF8)

# ---- row counts per table / index (metadata, no scan) ----------------------------------------------------
[IO.File]::WriteAllLines("$out\rowcounts.txt", (@("tbl|rows") + (Read-Rows "SELECT OBJECT_NAME(ps.object_id), SUM(ps.row_count) FROM sys.dm_db_partition_stats ps JOIN sys.objects o ON o.object_id = ps.object_id WHERE o.type = 'U' AND ps.index_id IN (0, 1) GROUP BY ps.object_id ORDER BY 1")), [Text.Encoding]::UTF8)

# ---- database / server facts ---------------------------------------------------------------------------
[IO.File]::WriteAllLines("$out\server.txt", (@("name|value") + (Read-Rows "SELECT 'database_name', DB_NAME() UNION ALL SELECT 'server_name', @@SERVERNAME UNION ALL SELECT 'product_version', CAST(SERVERPROPERTY('ProductVersion') AS nvarchar(64)) UNION ALL SELECT 'compatibility_level', CAST(compatibility_level AS nvarchar(16)) FROM sys.databases WHERE name = DB_NAME() UNION ALL SELECT 'collation', CAST(DATABASEPROPERTYEX(DB_NAME(), 'Collation') AS nvarchar(64)) UNION ALL SELECT 'recovery_model', CAST(DATABASEPROPERTYEX(DB_NAME(), 'Recovery') AS nvarchar(64)) UNION ALL SELECT 'log_reuse_wait_desc', CAST(log_reuse_wait_desc AS nvarchar(64)) FROM sys.databases WHERE name = DB_NAME()")), [Text.Encoding]::UTF8)

$cn.Close()
"procs/views/functions dumped: $($names.Count)"
Get-ChildItem "$out\procs" | Select-Object Name, @{n='Lines';e={(Get-Content $_.FullName).Count}} | Format-Table -AutoSize | Out-String -Width 160
"--- objects ---"; Get-Content "$out\objects.txt"
"--- row counts ---"; Get-Content "$out\rowcounts.txt"
"--- server ---"; Get-Content "$out\server.txt"
