<?php
/**
 * Funciones auxiliares del sistema
 */

function h(?string $s): string {
    return htmlspecialchars($s ?? '', ENT_QUOTES, 'UTF-8');
}

function currency($value): string {
    return '$ ' . number_format((float)$value, 2, ',', '.');
}

function dateES(?string $date): string {
    if (!$date) return '-';
    $t = strtotime($date);
    return date('d/m/Y', $t);
}

function estadoBadge(string $estado): string {
    $map = [
        'pendiente' => 'warning',
        'aprobado'  => 'success',
        'rechazado' => 'danger',
        'vencido'   => 'secondary',
    ];
    $c = $map[$estado] ?? 'secondary';
    return "<span class=\"badge bg-{$c}\">{$estado}</span>";
}

function redirect(string $url): void {
    header("Location: {$url}");
    exit;
}

function hasLibreOffice(): bool {
    if (PHP_OS_FAMILY === 'Darwin') {
        $paths = [
            '/Applications/LibreOffice.app/Contents/MacOS/soffice',
            '/Applications/LibreOffice.app/Contents/MacOS/soffice',
        ];
        foreach ($paths as $p) {
            if (file_exists($p)) return true;
        }
    }
    $which = trim(shell_exec('which libreoffice 2>/dev/null || which soffice 2>/dev/null') ?? '');
    return !empty($which);
}
