import { useState } from 'react';
import './index.css';

const DEFAULT_CODE = `tensor A = matrix[10, 10];
tensor B = matrix[10, 10];
tensor C = matmul(A, transpose(B));
scalar x = 3.14 + 2 * 5;`;

function App() {
  const [code, setCode] = useState(DEFAULT_CODE);
  const [loading, setLoading] = useState(false);
  const [ast, setAst] = useState([]);
  const [tokens, setTokens] = useState([]);
  const [sema, setSema] = useState(null);
  const [env, setEnv] = useState(null);
  const [error, setError] = useState(null);
  const [raw, setRaw] = useState(null);

  const compileCode = async () => {
    setLoading(true);
    setError(null);
    setAst([]);
    setTokens([]);
    setSema(null);
    setEnv(null);
    setRaw(null);

    try {
      const resp = await fetch('http://localhost:3001/api/compile', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ code })
      });
      const data = await resp.json();
      
      if (data.error) {
        setError(data.error);
        if (data.raw) setRaw(data.raw);
      } else {
        if (data.ast) setAst(data.ast);
        if (data.tokens) setTokens(data.tokens);
        if (data.sema) setSema(data.sema);
        if (data.env) setEnv(data.env);
      }
    } catch (err) {
      setError("Failed to connect to Local TinyTensor Node.js Backend.");
    } finally {
      setLoading(false);
    }
  };

  return (
    <div className="app-container">
      <header className="header">
        <h1>TinyTensor Web</h1>
      </header>
      
      <div className="grid">
        {/* Editor Panel */}
        <section className="panel">
          <h2>
            <svg width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="currentColor" strokeWidth="2" strokeLinecap="round" strokeLinejoin="round"><polyline points="16 18 22 12 16 6"></polyline><polyline points="8 6 2 12 8 18"></polyline></svg>
            Editor
          </h2>
          <textarea 
            className="editor-textarea"
            value={code}
            onChange={(e) => setCode(e.target.value)}
            spellCheck={false}
          />
          <button 
            className="compile-btn" 
            onClick={compileCode}
            disabled={loading}
          >
            {loading ? "Compiling..." : "Run & Compile"}
          </button>
        </section>

        {/* Output Panel */}
        <section className="panel" style={{ display: 'flex', flexDirection: 'column' }}>
          <h2>
            <svg width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="currentColor" strokeWidth="2" strokeLinecap="round" strokeLinejoin="round"><line x1="22" y1="12" x2="2" y2="12"></line><path d="M5.45 5.11L2 12v6a2 2 0 0 0 2 2h16a2 2 0 0 0 2-2v-6l-3.45-6.89A2 2 0 0 0 16.76 4H7.24a2 2 0 0 0-1.79 1.11z"></path><line x1="6" y1="16" x2="6.01" y2="16"></line><line x1="10" y1="16" x2="10.01" y2="16"></line></svg>
            Live Execution Output
          </h2>
          
          {(loading) && <div className="loading-pulse" style={{ color: 'var(--primary)', marginBottom: '1rem' }}>Processing tensor graphs...</div>}

          {error && (
            <div className="error-box">
              <strong style={{ display: 'block', marginBottom: '8px', color: '#f87171', fontSize: '1.05rem' }}>
                ⚠️ Compilation Terminated: {error}
              </strong>
              <div style={{ background: 'rgba(0,0,0,0.3)', padding: '12px', borderRadius: '6px', borderLeft: '3px solid #ef4444' }}>
                <span style={{ fontSize: '0.85rem', color: '#fca5a5', textTransform: 'uppercase', letterSpacing: '0.05em', marginBottom: '4px', display: 'block' }}>Error Details:</span>
                {raw ? (
                  <pre style={{ margin: 0, fontSize: 13, color: '#fca5a5', lineHeight: '1.4' }}>{raw}</pre>
                ) : (
                  <span style={{ fontSize: 13, color: '#fca5a5' }}>An unknown fault occurred during the {error} phase.</span>
                )}
              </div>
            </div>
          )}

          {!loading && tokens.length > 0 && (
            <>
              <h3 style={{ fontSize: '0.9rem', textTransform: 'uppercase', color: '#94a3b8', marginBottom: '0.5rem' }}>1. Lexical Tokens (Lexer)</h3>
              <div className="ast-view" style={{ display: 'flex', flexWrap: 'wrap', gap: '0.5rem', marginBottom: '1.5rem' }}>
                {tokens.map((tok, i) => (
                  <span key={i} style={{ background: 'rgba(99, 102, 241, 0.1)', padding: '0.2rem 0.5rem', borderRadius: '4px', border: '1px solid rgba(99,102,241,0.2)'}}>
                    {tok}
                  </span>
                ))}
              </div>
            </>
          )}

          {!loading && ast.length > 0 && (
            <>
              <h3 style={{ fontSize: '0.9rem', textTransform: 'uppercase', color: '#94a3b8', marginBottom: '0.5rem', marginTop: '1rem' }}>2. Abstract Syntax Tree (Parser)</h3>
              <div className="ast-view">
                {ast.join('\n')}
              </div>
            </>
          )}

          {!loading && sema && (
            <>
               <h3 style={{ fontSize: '0.9rem', textTransform: 'uppercase', color: '#94a3b8', marginBottom: '0.5rem', marginTop: '1rem' }}>3. Semantic Analysis (Symbol Table)</h3>
               <div className="ast-view" style={{ display: 'grid', gridTemplateColumns: '1fr 1fr', gap: '0.5rem' }}>
                 {Object.entries(sema).map(([name, type]) => (
                   <div key={name} style={{ display: 'flex', justifyContent: 'space-between', borderBottom: '1px solid rgba(255,255,255,0.1)', paddingBottom: '0.2rem'}}>
                     <span style={{ color: '#f8fafc' }}>{name}</span>
                     <span style={{ color: '#ec4899' }}>{type}</span>
                   </div>
                 ))}
               </div>
            </>
          )}

          {!loading && env && (
            <>
              <h3 style={{ fontSize: '0.9rem', textTransform: 'uppercase', color: '#94a3b8', marginBottom: '0.75rem', marginTop: '1rem' }}>4. Execution Memory (Interpreter)</h3>
              <div className="env-view">
                {Object.entries(env).map(([name, data]) => {
                  return (
                    <div className="env-item" key={name}>
                      <div className="env-item-header">
                        <span className="env-var-name">{name}</span>
                        <span className="env-var-type">{data.type}</span>
                      </div>
                      <div className="env-var-value">
                        {data.type === 'Scalar' ? (
                          data.value
                        ) : (
                          // It's a Matrix
                          Array.isArray(data.value) ? data.value.map((row, i) => (
                            <div className="matrix-row" key={i}>
                              [ {row.join(", ")} ]
                            </div>
                          )) : JSON.stringify(data.value)
                        )}
                      </div>
                    </div>
                  );
                })}
              </div>
            </>
          )}

          {!loading && !error && ast.length === 0 && tokens.length === 0 && !env && (
            <div style={{ color: '#64748b', fontSize: '0.9rem', fontStyle: 'italic', textAlign: 'center', marginTop: '2rem' }}>
              Write your TinyTensor script and click "Run & Compile" to see the Tokens, AST, and runtime memory state.
            </div>
          )}
        </section>
      </div>
    </div>
  );
}

export default App;
