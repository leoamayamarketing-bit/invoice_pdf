<?php
/**
 * Generador de documentos .docx (PHPWord) para facturas y presupuestos
 * Luego se convierte a PDF via LibreOffice headless
 */

require_once __DIR__ . '/../../vendor/autoload.php';

use PhpOffice\PhpWord\PhpWord;
use PhpOffice\PhpWord\IOFactory;
use PhpOffice\PhpWord\Shared\Html;

class DocxGenerator
{
    private PhpWord $phpWord;
    private array $doc;
    private array $items;
    private string $type;
    private string $outputDir;

    public function __construct(array $doc, array $items, string $type = 'quote')
    {
        $this->phpWord = new PhpWord();
        $this->doc     = $doc;
        $this->items   = $items;
        $this->type    = $type;
        $this->outputDir = __DIR__ . '/../../outputs/';
        if (!is_dir($this->outputDir)) {
            mkdir($this->outputDir, 0755, true);
        }
    }

    public function generate(): string
    {
        $section = $this->phpWord->addSection([
            'marginTop'    => 1200,
            'marginBottom' => 1200,
            'marginLeft'   => 1200,
            'marginRight'  => 1200,
        ]);

        $this->addCompanyHeader($section);
        $this->addDocumentTitle($section);
        $this->addClientData($section);
        $this->addItemsTable($section);
        $this->addTotals($section);
        $this->addTerms($section);
        $this->addFooter($section);

        $filename = preg_replace('/[^A-Za-z0-9_-]/', '_', $this->doc['numero']) . '.docx';
        $filepath = $this->outputDir . $filename;

        $writer = IOFactory::createWriter($this->phpWord);
        $writer->save($filepath);

        return $filepath;
    }

    private function addCompanyHeader($section): void
    {
        $table = $section->addTable(['borderSize' => 0]);
        $table->addRow();

        // Logo + empresa
        $cellL = $table->addCell(7000);
        $logoPath = __DIR__ . '/../../' . ($this->doc['logo'] ?? '');
        if (!empty($this->doc['logo']) && file_exists($logoPath)) {
            $cellL->addImage($logoPath, ['width' => 120, 'alignment' => 'start']);
        }
        $cellL->addText($this->doc['empresa_nombre'], ['bold' => true, 'size' => 13]);
        $cellL->addText('CUIT: ' . ($this->doc['empresa_cuit'] ?? ''), ['size' => 9]);
        $cellL->addText(($this->doc['empresa_direccion'] ?? ''), ['size' => 9]);
        $cellL->addText(
            ($this->doc['empresa_ciudad'] ?? '') . ', ' . ($this->doc['empresa_provincia'] ?? ''),
            ['size' => 9]
        );
        $cellL->addText(
            'Tel: ' . ($this->doc['empresa_telefono'] ?? '') . ' | Email: ' . ($this->doc['empresa_email'] ?? ''),
            ['size' => 8]
        );

        // Título del documento
        $cellR = $table->addCell(5000, ['alignment' => 'end']);
        if ($this->type === 'invoice') {
            $cellR->addText($this->doc['tipo'], ['bold' => true, 'size' => 16], ['alignment' => 'right']);
            $cellR->addText(
                'Pto. Venta: ' . ($this->doc['punto_venta'] ?? '') . ' | Nro: ' . ($this->doc['numero'] ?? ''),
                ['size' => 10],
                ['alignment' => 'right']
            );
        } else {
            $cellR->addText($this->doc['titulo'] ?? 'PRESUPUESTO', ['bold' => true, 'size' => 16], ['alignment' => 'right']);
            $cellR->addText('Nro: ' . ($this->doc['numero'] ?? ''), ['size' => 10], ['alignment' => 'right']);
        }
        $cellR->addText('Emisión: ' . dateES($this->doc['fecha_emision'] ?? ''), ['size' => 9], ['alignment' => 'right']);
        if ($this->type === 'quote') {
            $cellR->addText('Válido hasta: ' . dateES($this->doc['fecha_validez'] ?? ''), ['size' => 9], ['alignment' => 'right']);
        }

        $section->addTextBreak(1);
        $section->addText(str_repeat('_', 100), ['size' => 1]);
        $section->addTextBreak(1);
    }

    private function addDocumentTitle($section): void
    {
        // No needed, already in header
    }

    private function addClientData($section): void
    {
        $section->addText('DATOS DEL CLIENTE', ['bold' => true, 'size' => 10]);
        $section->addText('Cliente: ' . ($this->doc['cliente_nombre'] ?? ''), ['size' => 9]);
        $section->addText('CUIT/DNI: ' . ($this->doc['cliente_cuit'] ?? '-'), ['size' => 9]);
        $section->addText('Dirección: ' . ($this->doc['cliente_direccion'] ?? ''), ['size' => 9]);
        $section->addText(
            ($this->doc['cliente_ciudad'] ?? '') . ', ' . ($this->doc['cliente_provincia'] ?? ''),
            ['size' => 9]
        );
        $section->addTextBreak(1);
    }

    private function addItemsTable($section): void
    {
        $styleTable = [
            'borderSize'   => 6,
            'borderColor'  => '333333',
            'cellMargin'   => 60,
        ];
        $styleHeader = ['bold' => true, 'size' => 8];
        $styleCell   = ['size' => 8];

        $table = $section->addTable($styleTable);

        // Header
        $table->addRow();
        $headers = ['Descripción', 'Cant.', 'P. Unit.', 'IVA %', 'Subtotal'];
        $widths  = [5500, 1000, 2500, 1500, 2500];

        foreach ($headers as $i => $h) {
            $cell = $table->addCell($widths[$i], [
                'alignment' => ($i === 0 ? 'start' : 'center'),
                'bgColor'   => '333333',
            ]);
            $cell->addText($h, ['bold' => true, 'size' => 8, 'color' => 'FFFFFF'],
                ['alignment' => ($i === 0 ? 'left' : ($i === 3 ? 'center' : 'right'))]);
        }

        // Items
        foreach ($this->items as $it) {
            $table->addRow();
            $vals = [
                $it['descripcion'],
                (string)$it['cantidad'],
                '$ ' . number_format((float)$it['precio_unitario'], 2, ',', '.'),
                $it['iva_porcentaje'] . '%',
                '$ ' . number_format((float)$it['subtotal'], 2, ',', '.'),
            ];
            foreach ($vals as $i => $v) {
                $align = $i === 0 ? 'left' : 'right';
                $table->addCell($widths[$i])->addText($v, $styleCell, ['alignment' => $align]);
            }
        }

        $section->addTextBreak(1);
    }

    private function addTotals($section): void
    {
        $fmt = function ($v) {
            return '$ ' . number_format((float)$v, 2, ',', '.');
        };

        $section->addText('Subtotal: ' . $fmt($this->doc['subtotal']), ['size' => 9], ['alignment' => 'right']);

        if ((float)($this->doc['iva_total'] ?? 0) > 0.01) {
            $section->addText('IVA: ' . $fmt($this->doc['iva_total']), ['size' => 9], ['alignment' => 'right']);
        }

        $section->addText('TOTAL: ' . $fmt($this->doc['total']), ['bold' => true, 'size' => 11], ['alignment' => 'right']);

        $section->addTextBreak(1);
    }

    private function addTerms($section): void
    {
        if ($this->type === 'quote') {
            $section->addText('Términos y Condiciones', ['bold' => true, 'size' => 9]);

            if (!empty($this->doc['forma_pago'])) {
                $section->addText('Forma de pago: ' . $this->doc['forma_pago'], ['size' => 8]);
            }
            if (!empty($this->doc['plazo_entrega'])) {
                $section->addText('Plazo de entrega: ' . $this->doc['plazo_entrega'], ['size' => 8]);
            }
            if (!empty($this->doc['observaciones'])) {
                $section->addText($this->doc['observaciones'], ['size' => 8]);
            }

            $section->addTextBreak(1);
            $section->addText(
                'Este documento es un presupuesto sin validez fiscal.',
                ['italic' => true, 'size' => 7, 'color' => '888888']
            );
        }

        if ($this->type === 'invoice' && !empty($this->doc['cae'])) {
            $section->addTextBreak(1);
            $section->addText('CAE: ' . $this->doc['cae'], ['size' => 9], ['alignment' => 'center']);
            $section->addText('CAE Vencimiento: ' . dateES($this->doc['cae_vencimiento'] ?? ''), ['size' => 9], ['alignment' => 'center']);
        }
    }

    private function addFooter($section): void
    {
        $section->addTextBreak(1);
        $section->addText(str_repeat('_', 100), ['size' => 1]);
        $section->addText(
            ($this->doc['empresa_nombre'] ?? '') . ' | CUIT: ' . ($this->doc['empresa_cuit'] ?? '') .
            ' | ' . ($this->doc['empresa_direccion'] ?? '') . ' | Tel: ' . ($this->doc['empresa_telefono'] ?? ''),
            ['size' => 7, 'color' => '666666'],
            ['alignment' => 'center']
        );
        $section->addText(
            'Email: ' . ($this->doc['empresa_email'] ?? '') .
            ($this->type === 'invoice' ? ' | IVA: ' . ($this->doc['condicion_iva'] ?? '') : ''),
            ['size' => 7, 'color' => '666666'],
            ['alignment' => 'center']
        );
    }

    public static function docxToPdf(string $docxPath): ?string
    {
        $pdfPath = preg_replace('/\.docx$/i', '.pdf', $docxPath);

        $soffice = '';
        if (PHP_OS_FAMILY === 'Darwin') {
            $paths = [
                '/Applications/LibreOffice.app/Contents/MacOS/soffice',
                '/Applications/LibreOffice.app/Contents/MacOS/soffice',
            ];
            foreach ($paths as $p) {
                if (file_exists($p)) { $soffice = $p; break; }
            }
            if (!$soffice) {
                $which = trim(shell_exec('which soffice 2>/dev/null') ?? '');
                if ($which) $soffice = $which;
            }
        } else {
            $which = trim(shell_exec('which libreoffice 2>/dev/null || which soffice 2>/dev/null') ?? '');
            if ($which) $soffice = $which;
        }

        if (!$soffice) {
            return null;
        }

        $escapedDocx = escapeshellarg($docxPath);
        $cmd = "{$soffice} --headless --convert-to pdf --outdir " .
            escapeshellarg(dirname($pdfPath)) . " {$escapedDocx} 2>/dev/null";
        shell_exec($cmd);

        return file_exists($pdfPath) ? $pdfPath : null;
    }
}
