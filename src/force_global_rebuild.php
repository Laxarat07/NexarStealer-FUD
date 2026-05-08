<?php
// src/force_global_rebuild.php
// This script forces a rebuild of all stubs in the downloads/ directory
// to ensure they use the latest hardened harvest code.

if (php_sapi_name() !== 'cli') {
    die("Access denied: CLI only.");
}

require_once __DIR__ . '/../config.php';
require_once __DIR__ . '/build_engine.php';

$conn = get_db_connection();
if (!$conn) {
    die("Database connection failed.\n");
}

$downloads_dir = __DIR__ . "/../downloads";
if (!is_dir($downloads_dir)) {
    mkdir($downloads_dir, 0755, true);
}

// Clear the object file cache to be ABSOLUTELY sure we are using the latest code
echo "[*] Clearing object file cache (obj/ folder)...\n";
$obj_dir = __DIR__ . "/obj";
if (is_dir($obj_dir)) {
    $files = glob($obj_dir . '/*.o');
    foreach($files as $file){
        unlink($file);
    }
}

$users = $conn->query("SELECT custom_id, username FROM users");
if (!$users) {
    die("Failed to fetch users: " . $conn->error . "\n");
}

echo "[*] Starting Global Rebuild of " . $users->num_rows . " stubs...\n";

while ($row = $users->fetch_assoc()) {
    $custom_id = $row['custom_id'];
    $username = $row['username'];
    $api_url = "https://quaxcheck.com.tr/api/gate.php";
    $output_exe = $downloads_dir . "/" . $username . ".exe";

    echo "[*] Building for User: $username (ID: $custom_id)... ";
    
    // Using the synchronous build_engine function for reliability in this script
    $result = run_kynix_build($custom_id, $output_exe);

    if ($result['success']) {
        echo "SUCCESS\n";
    } else {
        echo "FAILED\n";
        echo "    Error: " . $result['log'] . "\n";
    }
}

$conn->close();
echo "[✓] Global Rebuild Complete.\n";
?>
