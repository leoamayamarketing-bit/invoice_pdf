#!/usr/bin/env php
<?php
/**
 * Script de setup: instala dependencias con Composer y verifica requisitos
 * Uso: php setup.php
 */

echo "=== Setup Sistema Facturacion ===\n\n";

// 1. Verificar PHP
echo "[1] PHP version: " . PHP_VERSION . "\n";

// 2. Verificar Composer
$composer = trim(shell_exec('which composer 2>/dev/null || which composer.phar 2>/dev/null') ?? '');
if ($composer) {
    echo "[2] Composer: $composer\n";
    echo "    Instalando dependencias...\n";
    chdir(__DIR__);
    passthru('composer install 2>&1');
} else {
    echo "[2] Composer no encontrado.\n";
    echo "    Descargar desde https://getcomposer.org/download/\n";
    echo "    Luego ejecutar: composer install\n";
}

// 3. Verificar LibreOffice
echo "\n[3] LibreOffice: ";
if (PHP_OS_FAMILY === 'Darwin') {
    $lo = '/Applications/LibreOffice.app/Contents/MacOS/soffice';
    if (file_exists($lo)) {
        echo "OK ($lo)\n";
    } else {
        echo "NO INSTALADO. La conversion a PDF no estara disponible.\n";
        echo "    Descargar: https://www.libreoffice.org/download/\n";
    }
} else {
    $which = trim(shell_exec('which libreoffice 2>/dev/null || which soffice 2>/dev/null') ?? '');
    echo $which ? "OK ($which)\n" : "NO INSTALADO\n";
}

// 4. Verificar carpeta outputs
if (!is_dir(__DIR__ . '/outputs')) {
    mkdir(__DIR__ . '/outputs', 0755, true);
    echo "[4] Carpeta outputs/ creada.\n";
} else {
    echo "[4] Carpeta outputs/ OK\n";
}

echo "\n=== Setup completo ===\n";
