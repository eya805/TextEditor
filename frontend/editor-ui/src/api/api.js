// health connection status GET request

export async function fetchHealthStatus() {
    try {
        const response = await fetch('/api/health');

        if (!response.ok) {
            throw new Error(`HTTP error! status: ${response.status}`);
        }
        const data = await response.json();
        return data;
    } catch (error) {
        console.error('faild to fetch Health connection status:', error);
        throw error;
    }
};


// GET request for text status 

export async function fetchTextStatus() {
    try {
        const response = await fetch('/api/text');

        if (!response.ok) {
            throw new Error(`HTTP error! status: ${response.status}`);
        }
        const data = await response.json();
        return data;
    } catch (error) {
        console.error('faild to fetch Text status:', error);
        throw error;
    }
};

// Get request for list files 

export async function fetchFilesList() {
    try {
        const response = await fetch('/api/files');
        if (!response.ok) {
            throw new Error(`HTTP error! status: ${response.status}`);
        }
        const data = await response.json();
        return data;
    } catch (error) {
        console.error('faild to fetch Files list:', error);
        throw error;
    }
};

// Post request for new file creation

export async function createNewFile() {
    try {
        const response = await fetch('/api/new', {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json',
            },
            body: JSON.stringify({})
        });

        if (!response.ok) {
            throw new Error(`HTTP error! status: ${response.status}`);
        }
        return await response.json();
    }
    catch (error) {
        console.error('Failed to create new file:', error);
        throw error;
    }
};

// Post request for file insert 

export async function insertFileContent({ position, text, deleteLength }) {
    try {
        const response = await fetch('/api/insert', {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json',
            },
            body: JSON.stringify({ position, text, deleteLength }),
        });

        if (!response.ok) {
            throw new Error(`HTTP error! status: ${response.status}`);
        }
        return await response.json();
    }
    catch (error) {
        console.error('Failed to insert file content:', error);
        throw error;
    }
};

// Post request for file delete

export async function deleteFileContent({ position, length }) {
    try {
        const response = await fetch('/api/delete', {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json',
            },
            body: JSON.stringify({ position, length }),
        });

        if (!response.ok) {
            throw new Error(`HTTP error! status: ${response.status}`);
        }
        return await response.json();
    }
    catch (error) {
        console.error('Failed to delete file content:', error);
        throw error;
    }
};


// post request for file save 
export async function saveFileContent({ filename, overwrite }) {

    try {
        const response = await fetch('/api/save', {
            method: "POST",
            headers: {
                'Content-Type': 'application/json',
            },
            body: JSON.stringify({ filename, overwrite }),
        });

        if (!response.ok) {
            throw new Error(`HTTP error! status: ${response.status}`);
        }
        return await response.json();
    }
    catch (error) {
        console.error('Failed to save file content:', error);
        throw error;
    }
}


// post request for undo 
export async function undoFileContent() {
    try {
        const response = await fetch('/api/undo', {
            method: "POST",
            body: JSON.stringify({}),
            headers: {
                'Content-Type': 'application/json',
            },
        });

        if (!response.ok) {
            throw new Error(`HTTP error! status: ${response.status}`);
        }
        return await response.json();
    }
    catch (error) {
        console.error('Failed to undo file content:', error);
        throw error;
    }
};

// post request for redo
export async function redoFileContent() {
    try {
        const response = await fetch('/api/redo', {
            method: "POST",
            body: JSON.stringify({}),
            headers: {
                'Content-Type': 'application/json',
            },
        });

        if (!response.ok) {
            throw new Error(`HTTP error! status: ${response.status}`);
        }
        return await response.json();
    }
    catch (error) {
        console.error('Failed to redo file content:', error);
        throw error;
    }
};


// post for searching text in file

export async function searchInFile({ query , caseSensitive }) {
    try {
        const response = await fetch('/api/search', {
            method: "POST",
            headers: {
                'Content-Type': 'application/json',
            },
            body: JSON.stringify({ query , caseSensitive }),
        });

        if (!response.ok) {
            throw new Error(`HTTP error! status: ${response.status}`);
        }
        return await response.json();
    }
    catch (error) {
        console.error('Failed to search in file:', error);
        throw error;
    }
};  

// post for open file 
export async function openFile({ filename }) {
    try {
        const response = await fetch('/api/open', {
            method: "POST",
            headers: {
                'Content-Type': 'application/json',
            },
            body: JSON.stringify({ filename }),
        });

        if (!response.ok) {
            throw new Error(`HTTP error! status: ${response.status}`);
        }
        return await response.json();
    }
    catch (error) {
        console.error('Failed to open file:', error);
        throw error;
    }
};  

async function analysisRequest(path, body) {
    const options = body === undefined ? {} : {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify(body),
    };
    const response = await fetch('/api/' + path, options);
    const data = await response.json();
    if (!response.ok) throw new Error(data.message);
    return data;
}

export const fetchStats = () => analysisRequest('stats');
export const fetchFrequency = () => analysisRequest('frequency');
export const replaceText = (body) => analysisRequest('replace', body);
