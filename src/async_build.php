<?php
// src/async_build.php - CLI background build worker
if (php_sapi_name() !== 'cli') {
    die("Access denied: CLI only.");
}

if ($argc < 3) {
    die("Usage: php async_build.php <custom_id> <output_path>");
}

$custom_id = $argv[1];
$output_path = $argv[2];

// Enhanced logging
$log_file = dirname(dirname(__DIR__)) . '/logs/async_build.log';
if (!is_dir(dirname($log_file))) @mkdir(dirname($log_file), 0777, true);

function log_message($message) {
    global $log_file;
    $timestamp = date('Y-m-d H:i:s');
    $log_entry = "[$timestamp] $message\n";
    file_put_contents($log_file, $log_entry, FILE_APPEND);
    error_log($message);
}

log_message("=== BACKGROUND BUILD STARTED ===");
log_message("Custom ID: $custom_id");
log_message("Output Path: $output_path");

require_once __DIR__ . '/build_engine.php';

log_message("Build engine loaded, starting build process...");

$result = run_kynix_build($custom_id, $output_path);

if ($result['success']) {
    log_message("Background build COMPLETED for ID: $custom_id. Output: $output_path");
    log_message("Build log: " . substr($result['log'], 0, 500) . "...");
} else {
    log_message("Background build FAILED for ID: $custom_id. Log: " . $result['log']);
}

log_message("=== BACKGROUND BUILD FINISHED ===");
