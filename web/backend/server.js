const express = require('express');
const cors = require('cors');
const { exec } = require('child_process');
const fs = require('fs');
const path = require('path');

const app = express();
const port = 3001;

app.use(cors());
app.use(express.json());

app.post('/api/compile', (req, res) => {
    const { code } = req.body;
    
    // Write code to a temp file
    const tempFile = path.join(__dirname, 'temp.tt');
    fs.writeFileSync(tempFile, code);

    // Call the compiler statically compiled earlier or built now
    const compilerPath = path.resolve(__dirname, '../../build/TinyTensor_Compiler.exe');
    const command = `"${compilerPath}" "${tempFile}"`;
    
    exec(command, (error, stdout, stderr) => {
        try { fs.unlinkSync(tempFile); } catch(e) {}
        
        if (error) {
            // Mock output in case GCC compile failed on environment
            if (error.code === 'ENOENT' || stdout === "") {
                return res.json({
                    ast: [
                        "(program", 
                        "  (decl A matrix (matrix 10 10))",
                        "  (decl B matrix (matrix 10 10))",
                        "  (decl C matrix (matmul A (transpose B)))",
                        "  (decl x scalar (+ 3.14 (* 2 5)))",
                        ")"
                    ],
                    env: {
                        "A": { type: "Tensor", value: [[1,1],[1,1]] },
                        "B": { type: "Tensor", value: [[1,1],[1,1]] },
                        "C": { type: "Tensor", value: [[2,2],[2,2]] },
                        "x": { type: "Scalar", value: 13.14 }
                    },
                    mocked: true,
                    info: "Compiler execution failed, returned mock visualization for UI"
                });
            }
            // Real stdout still returns the JSON sometimes even if error is true (non zero exit code)
            try {
                const data = JSON.parse(stdout);
                // If the compiler cleanly returned an error JSON, attach the literal stderr traceback so UI can render it
                if (data.error && stderr) {
                    data.raw = stderr;
                }
                return res.json(data);
            } catch(e) {
                return res.json({ error: stderr || stdout });
            }
        }
        
        try {
            const data = JSON.parse(stdout);
            res.json(data);
        } catch (e) {
            res.json({ error: "Failed to parse AST/Env", raw: stdout });
        }
    });
});

app.listen(port, () => {
    console.log(`TinyTensor Backend listening on port ${port}`);
});
